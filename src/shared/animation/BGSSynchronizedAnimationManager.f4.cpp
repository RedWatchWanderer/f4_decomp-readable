// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSScrapArray.h"
#include "Setting.h"

// @f4 0x14080cbc0
namespace ns_BGSSynchronizedAnimationInstance_AddCharactersToScene {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class BSAnimationGraphManager {
public:
  struct Methods {
    void (*destroy)(BSAnimationGraphManager *, unsigned);
  } *methods;
  long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class AnimationGraphHolder {
public:
  struct Methods {
    void *other[4];
    bool (*getManager)(AnimationGraphHolder *, BSAnimationGraphManager *&);
  } *methods;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[24];
  AnimationGraphHolder graphHolder;
};
class CFilter {
public:
  unsigned uiFilter;
};
class bhkNPCollisionObject {
public:
  struct Methods {
    void *other[48];
    void (*setFilter)(bhkNPCollisionObject *, unsigned);
  } *methods;
  CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x134 - 0x50];
  unsigned actorState;
  char actorData[0x43c - 0x138];
  unsigned uiFlags;
  bhkCharacterController *GetCharController() const;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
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
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class hknpBSWorld;
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *);
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class WorldLock {
public:
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock() : world(0), mode(None) {}
  WorldLock(hknpBSWorld *p) : world(p), mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  void Release() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
  ~WorldLock() { Release(); }
  void Take(WorldLock &other) {
    if (world != other.world) {
      Release();
      world = other.world;
      mode = other.mode;
      other.world = 0;
    }
  }
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned data[2];
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
struct __declspec(align(16)) CharacterData {
  struct Transform {
    float rotation[3][4], translation[3], scale;
  };
  Transform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  BSFixedString sEventName;
  ObjectRefHandle hRefr;
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } DeltaTransformSourceA;
  BSFixedString AnimationName;
  float LastFrameZTranslation, LastFrameZDelta;
  unsigned uiStoredCollisionGroup, CharacterStateType;
  bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly,
      bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  explicit BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &rhs) const { return ptr != rhs.ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<T> begin() const {
    T *first = !size ? 0 : static_cast<T *>(data);
    return BSTArrayIterator<T>(first);
  }
  BSTArrayIterator<T> end() const {
    T *last = !size ? 0 : static_cast<T *>(data) + size;
    return BSTArrayIterator<T>(last);
  }
};
class BGSSynchronizedAnimationInstance {
public:
  char ownership[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  CharacterData *pLeadCharacter;
  char synchronization[0xa0 - 0x50];
  unsigned uiCurrentNumCharactersInScene, uiCharacterUpdated;
  unsigned __int64 uiStartTime;
  bool AddCharactersToScene();
};
struct ChangeRegistrationForTransformDelta {
  BGSSynchronizedAnimationInstance &rSyncScene;
  Actor &rActor;
  bool bRegisterScene;
};
struct VisitGraph {
  ChangeRegistrationForTransformDelta &operation;
};
extern void BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(BSAnimationGraphManager *, VisitGraph &);
extern unsigned __int64 appTimer_uiLastTime;
// src: PC_PDB_2019 0x14080cbc0
bool BGSSynchronizedAnimationInstance::AddCharactersToScene() {
  ReadGuard guard(CharacterALock);
  WorldLock currentWorld;
  pLeadCharacter = static_cast<CharacterData *>(CurSceneCharactersA.data);
  uiStartTime = appTimer_uiLastTime;
  uiCurrentNumCharactersInScene = CurSceneCharactersA.size;
  for (CharacterData &character : CurSceneCharactersA) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(character.hRefr, spref);
    Actor *actor =
        spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (actor) {
      actor->uiFlags |= 1u << 23;
      {
        ChangeRegistrationForTransformDelta operation = {*this, *actor, true};
        VisitGraph visit = {operation};
        BSAnimationGraphManager *manager = 0;
        if (actor->graphHolder.methods->getManager(&actor->graphHolder,
                                                   manager))
          BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(manager, visit);
        if (manager)
          manager->Release();
      }
      actor->actorState |= 1u << 21;
      if (&character != pLeadCharacter) {
        bhkCharacterController *controller = actor->GetCharController();
        if (controller) {
          {
            WorldLock next(bhkNPCollisionObject_GetWorld(controller));
            currentWorld.Take(next);
          }
          CFilter cfilter = controller->GetCollisionFilterInfo();
          cfilter.uiFilter = (cfilter.uiFilter & 0xffff) |
                             (pLeadCharacter->uiStoredCollisionGroup << 16);
          controller->methods->setFilter(controller, cfilter.uiFilter);
        }
      }
    }
    character.bAddedToScene = true;
  }
  return true;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_AddCharactersToScene

// @f4 0x14080ce90
namespace ns_BGSSynchronizedAnimationInstance_ContainsCharacterRefr {
class HandleManager;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: the compiler can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

class Actor;

// A read/write lock.
class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a lock for writing for its scope.
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

class BGSSynchronizedAnimationInstance
{
public:
    // One character taking part in the scene.  src: PC_PDB_2019 (name, 0x150 bytes); field names reasoned
    struct CharacterData
    {
        char cAnimData[0x108];                 // 0x000
        ObjectRefHandle hRefr;                 // 0x108
        char cTimingData[0x142 - 0x10C];       // 0x10C
        bool bInScene;                         // 0x142
        bool bRemoved;                         // 0x143
        bool bNeedsRevert;                     // 0x144
        char cPad145[0x150 - 0x145];           // 0x145
    };

    // The scene's characters (an array with a 16-byte aligned heap allocator).
    class CharacterArray
    {
    public:
        typedef BSTArrayIterator<CharacterData> iterator;
        iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
        iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

        CharacterData* pData;      // 0x00
        unsigned int uiCapacity;   // 0x08
        unsigned int uiPad0C;      // 0x0C
        unsigned int uiSize;       // 0x10
    };

    bool ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene);
    void RevertActorForSyncAnim(Actor& arActor);

    void* pTransformDeltaSinkVtable;         // 0x00 BSTEventSink<BSTransformDeltaEvent>
    unsigned int uiRefCount;                 // 0x08 BSIntrusiveRefCounted
    CharacterArray CurSceneCharactersA;      // 0x10
    char cAllSceneCharactersA[0x18];         // 0x28
    BSReadWriteLock CharacterALock;          // 0x40
};

// src: PC_PDB_2019 0x14080ce90
// Whether the reference is one of the scene's characters; with abRemoveFromScene the character is marked removed and an
// actor's animation state is reverted.
bool BGSSynchronizedAnimationInstance::ContainsCharacterRefr(ObjectRefHandle ahRefr, bool abRemoveFromScene)
{
    bool bFound = false;
    Actor* pActorToRevert = 0;
    {
        BSAutoReadLock kLock(&CharacterALock);
        for (CharacterArray::iterator it = CurSceneCharactersA.begin(), itEnd = CurSceneCharactersA.end(); it != itEnd; ++it)
        {
            bFound = it->bInScene && it->hRefr == ahRefr;
            if (bFound)
            {
                if (abRemoveFromScene)
                {
                    NiPointer<TESObjectREFR> sprefr;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->hRefr, sprefr);
                    if (sprefr && sprefr->cFormType == 0x41)
                        pActorToRevert = reinterpret_cast<Actor*>(sprefr.m_pObject);
                    it->bRemoved = true;
                    it->bNeedsRevert = true;
                }
                break;
            }
        }
    }
    if (pActorToRevert)
    {
        BSAutoWriteLock kLock(&CharacterALock);
        RevertActorForSyncAnim(*pActorToRevert);
    }
    return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_ContainsCharacterRefr

// @f4 0x14080d000
namespace ns_BGSSynchronizedAnimationInstance_GetCharacters {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESObjectREFR;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void AddUnique(const T& item)
    {
        if (GetItemIndex(item) == (uint32_t)-1) {
            Add(item);
        }
    }
};

// A handle into the object handle table.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return iHandle == other.iHandle; }

    uint32_t iHandle;
};

// A typed handle.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Unknown_Handle;

// A reader-writer lock.  src: PC_PDB_2019 BSReadWriteLock
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSReadLockPolicy>)
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// One character of a synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance::CharacterData
struct Unknown_CharacterData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t sEventName;
    Unknown_Handle hRefr;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t AnimationName;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
};

// A position in the character array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_CharacterData* item) : item(item) {}
    Unknown_CharacterData& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_CharacterData* item;
};

// The characters of a scene, on the aligned heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_CharacterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_CharacterData* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_CharacterData*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_CharacterData* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_CharacterData*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A running synchronized animation.  src: PC_PDB_2019 BGSSynchronizedAnimationInstance
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    void GetCharacters(BSScrapArray<Unknown_Handle>& arCharacterArray) const;

    uint32_t refCount;
    Unknown_CharacterArray CurSceneCharactersA;
    uint64_t AllSceneCharactersA;
    uint64_t unk30;
    uint64_t unk38;
    mutable BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080d000
// Adds the handle of every character of the scene to arCharacterArray, each once.
void BGSSynchronizedAnimationInstance::GetCharacters(BSScrapArray<Unknown_Handle>& arCharacterArray) const
{
    BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(CharacterALock);
    for (auto& character : CurSceneCharactersA) {
        Unknown_Handle hRefr = character.hRefr;
        if (arCharacterArray.GetItemIndex(hRefr) == (uint32_t)-1) {
            arCharacterArray.Add(hRefr);
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_GetCharacters

// @f4 0x14080d150
namespace ns_BGSSynchronizedAnimationInstance_PrintDebugText {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
};
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class IDebugText {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void Print(int aiColumn, int aiType, const char *apFormat, ...);
};
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  HandleBase handle;
  const char *GetBaseFullName() const;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern int BSsprintf(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned &aHandle, TESObjectREFR *&spSmartPointerOut);
extern const char string_506[];
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  char DeltaTransformSourceA[24];
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[16];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  char CharacterALock[8];
  CharacterData *pLeadCharacter;
  NiTransform LeadOffsetMS;
  float fSceneLocalTimeOffset;
  float fTotalSyncTime;
  unsigned uiFramesSinceProcessed;
  unsigned uiNumCharactersInScene;
  unsigned uiCurrentNumCharactersInScene;
  void PrintDebugText(IDebugText &arText) const;
};
// src: PC_PDB_2019 0x14080d150
void BGSSynchronizedAnimationInstance::PrintDebugText(IDebugText &arText) const {
  if (CurSceneCharactersA.size) {
    char pdebugTxtA[260];
    BSsprintf(pdebugTxtA, 260, string_506, uiCurrentNumCharactersInScene,
              uiNumCharactersInScene);
    arText.Print(0, 1, pdebugTxtA);
    arText.Print(0, 1, "Sync Actor Info:");
    arText.Print(0, 1, "---------------------------------------");
    for (CharacterData *it = CurSceneCharactersA.begin(),
                       *end = CurSceneCharactersA.end();
         it != end; ++it) {
      TESObjectREFR *resolved = 0;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(it->hRefr, resolved);
      RefPtr owner;
      owner.ref = resolved;
      TESObjectREFR *spref = owner.ref;
      if (spref) {
        char markDiffStr[260];
        BSsprintf(markDiffStr, 260, "(At Mark)");
        BSsprintf(pdebugTxtA, 260, "%s %s",
                  spref->GetBaseFullName() ? spref->GetBaseFullName()
                                               : "No Reference Name",
                  markDiffStr);
        arText.Print(0, 1, pdebugTxtA);
      }
    }
  }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_PrintDebugText

// @f4 0x14080d310
namespace ns_BGSSynchronizedAnimationInstance_LoadGame {
class BSFixedString
{
public:
    BSFixedString(const char* a_string);
    ~BSFixedString();

    void* data;
};

struct RefHandle
{
    RefHandle();

    uint32_t handle;
};

class TESObjectREFR : public TESForm
{
public:
    virtual ~TESObjectREFR();

    RefHandle GetHandle();
};

struct Entry
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint32_t unk140;
    uint8_t unk144;
    uint8_t loaded;
    uint16_t unk146;
    uint64_t unk148;
};

void BGSLoadGameBuffer_LoadDataEndian(void* a_stream, void* a_dest, uint32_t a_size, uint32_t a_count);
bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
void BGSLoadGameBuffer_LoadStringA_char(void* a_stream, char* a_buffer);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct EntryArray
{
    void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(bool a_free);

    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct ExtraArray
{
    void BSTSmallArrayHeapAllocatorCore_Deallocate();

    void* GetData() { return (capacity & 0x80000000) ? &data : data; }

    void Clear()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
    }

    uint32_t capacity;
    uint32_t unk04;
    void* data;
    uint32_t size;
    uint32_t unk14;
};

class LoadedRefList
{
public:
    void BGSSynchronizedAnimationInstance_LoadGame(void* a_stream);

    bool BGSSynchronizedAnimationInstance_AddCharacter(const RefHandle& a_ref, const BSFixedString& a_name);
    void BGSSynchronizedAnimationInstance_AddCharactersToScene();
    void BGSSynchronizedAnimationInstance_Revert();

    uint64_t unk00;
    uint64_t unk08;
    EntryArray entries;
    ExtraArray extra;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t savedCount;
    uint32_t loadedCount;
};

void LoadedRefList::BGSSynchronizedAnimationInstance_LoadGame(void* a_stream)
{
    BGSLoadGameBuffer_LoadDataEndian(a_stream, &unk90, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(a_stream, &loadedCount, 4, 4);
    entries.BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(true);
    extra.Clear();

    uint32_t count;
    BGSLoadGameBuffer_LoadDataEndian(a_stream, &count, 4, 4);
    savedCount = count;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
        TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID));
        char name[260];
        BGSLoadGameBuffer_LoadStringA_char(a_stream, name);
        bool added = true;
        if (ref) {
            added = BGSSynchronizedAnimationInstance_AddCharacter(ref->GetHandle(), BSFixedString(name));
        }
        uint8_t loaded = 0;
        BGSLoadGameBuffer_LoadDataEndian(a_stream, &loaded, 1, 1);
        if (added && entries.size) {
            entries.data[entries.size - 1].loaded = loaded;
        }
    }

    loadedCount = entries.size;
    if (loadedCount == savedCount) {
        BGSSynchronizedAnimationInstance_AddCharactersToScene();
    } else {
        BGSSynchronizedAnimationInstance_Revert();
    }

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t skipped;
        BGSLoadGameBuffer_LoadDataEndian(a_stream, &skipped, 4, 4);
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_LoadGame

// @f4 0x14080e450
namespace ns_BGSSynchronizedAnimationInstance_GetAnimTransformForCharacter {
class BSFixedString {
public:
  unsigned int QLength() const throw();
  const char *pString;
};

class NiMatrix3 {
public:
  float entry[3][4];
};
class NiQuaternion {
public:
  float w, x, y, z;
  void ToRotation(NiMatrix3 &rot) const throw();
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  void MakeIdentity() throw();
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class BSTEventSinkBase {
public:
  virtual ~BSTEventSinkBase();
  void *sinkData[2];
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  operator T *() const throw() { return ptr; }
  T *ptr;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual void Unk1();
  virtual void Unk2();
  virtual void Unk3();
  virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkBase, public IAnimationGraphManagerHolder {};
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

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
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

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned int capacity;
  BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { BSTArrayBase_ctor(this); }
  ~BSScrapArray() throw() {
    T *items = static_cast<T *>(data);
    if (items) {
      unsigned int count = size;
      if (count != 0) {
        unsigned long long n = count;
        do {
          items->~T();
          ++items;
          --n;
        } while (n != 0);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned int i) throw() { return static_cast<T *>(data)[i]; }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ~UtilsClipData() throw();
  char clipData[0x18];
  float fLocalTime;
  char pad1c[4];
};
template <class F> struct VisithkbGraphFunctor {
  F &functor;
};
bool SumAnimationDataToTime(const BSScrapArray<UtilsClipData> &arClipData, float afTime, NiPoint3 &arTranslate,
                            NiQuaternion &arRotation) throw();
} // namespace AnimationSystemUtils

namespace {
struct GetAnimTimeFunctor {
  const BSFixedString &animName;
  BSScrapArray<AnimationSystemUtils::UtilsClipData> &clipData;
};
} // namespace

extern void BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetAnimTimeFunctor(const BSAnimationGraphManager *self,
                          const AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> &arFunctorC) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x128 - 0x10c];
  BSFixedString strAnimName;
};

class BGSSynchronizedAnimationInstance {
public:
  bool GetAnimTransformForCharacter(CharacterData *apCharData, NiTransform &arAnimTransform, float &afAnimTime) const;
};

// src: PC_PDB_2019 0x14080e450
bool BGSSynchronizedAnimationInstance::GetAnimTransformForCharacter(CharacterData *apCharData,
                                                                     NiTransform &arAnimTransform,
                                                                     float &afAnimTime) const {
  bool bresult = false;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apCharData->hRef, spref);
  if (spref) {
    Actor *pactor = spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (pactor) {
      BSScrapArray<AnimationSystemUtils::UtilsClipData> allClipData;
      BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
      pactor->GetAnimationGraphManagerImpl(spgraphManager);
      if (spgraphManager) {
        GetAnimTimeFunctor getTimeFunc = {apCharData->strAnimName, allClipData};
        AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> myhkbVisitor = {getTimeFunc};
        BSAnimationGraphManager_VisitActiveGraph_AnimationSystemUtils_VisithkbGraphFunctor_GetAnimTimeFunctor(spgraphManager, myhkbVisitor);
        if (allClipData.size == 1 && apCharData->strAnimName.QLength()) {
          NiQuaternion animTotalRotationQ;
          AnimationSystemUtils::SumAnimationDataToTime(allClipData, allClipData[0].fLocalTime,
                                                       arAnimTransform.m_Translate, animTotalRotationQ);
          animTotalRotationQ.ToRotation(arAnimTransform.m_Rotate);
          arAnimTransform.m_fScale = 1.0f;
          afAnimTime = allClipData[0].fLocalTime;
          bresult = true;
        } else {
          arAnimTransform.MakeIdentity();
        }
      }
    }
  }
  return bresult;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_GetAnimTransformForCharacter

// @f4 0x14080e620
namespace ns_BGSSynchronizedAnimationInstance_UpdateCurrentWorldSpacePosition {
// src: PC_PDB_2019 0x14080e620

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arString);
    const char* QString() const;
    unsigned int QLength() const;
    void* pData;
};

struct ClipGen {
    char pad00[0x28];
    BSFixedString kAnimName;
};

class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o) { float fW = o.w; float fZ = o.z; float fY = o.y; float fX = o.x; x = fX; y = fY; z = fZ; w = fW; return *this; }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform {
public:
    NiTransform operator*(const NiTransform& arXform) const;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESFormBase {
public:
    virtual ~TESFormBase();
    char pad08[0x18];
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject {
public:
    void GetTransform(NiTransform& arTransform) const;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <unsigned int N> class BSStaticStringT {
public:
    BSStaticStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const char* c_str() const { return pString ? pString : ""; }
    char cBuffer[N];
    const char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};


namespace FilePathUtilities {
    bool SplitPath(const char* apPath, BSStaticStringT<260>& arPath, BSStaticStringT<260>& arFilename);
}

namespace AnimationSystemUtils {
    struct UtilsClipData {
        UtilsClipData();
        ~UtilsClipData();
        void* p0;
        ClipGen* pClip;
        void* p10;
        void* p18;
    };
    bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arData);
}

struct __declspec(align(16)) CharacterData {
    char pad00[0x80];
    NiTransform kWorldTransform;     // 0x80
    NiTransform kOffset;             // 0xc0
    BSFixedString kEvent;            // 0x100
    BSPointerHandle<TESObjectREFR> kHandle;  // 0x108
    char pad10c[0x128 - 0x10c];
    BSFixedString kClipName;         // 0x128
    char pad130[0x150 - 0x130];
};

template <class T> class BSTArray {
public:
    T* begin() { if (!uiSize) return 0; return pData; }
    T* end() { if (!uiSize) return 0; return pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;
};

class BGSSynchronizedAnimationInstance {
public:
    void UpdateCurrentWorldSpacePosition();
    void* vtbl;
    unsigned int uiRefCount;
    BSTArray<CharacterData> CurSceneCharactersA;
};

void BGSSynchronizedAnimationInstance::UpdateCurrentWorldSpacePosition()
{
    for (CharacterData* p = CurSceneCharactersA.begin(), *e = CurSceneCharactersA.end(); p != e; ++p) {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(p->kHandle, spref);
        if (spref) {
            if (p->kClipName.QLength() == 0) {
                AnimationSystemUtils::UtilsClipData clipData;
                if (AnimationSystemUtils::GetClipInfoFromEvent(*spref, p->kEvent, clipData)) {
                    BSStaticStringT<260> path;
                    BSStaticStringT<260> filename;
                    FilePathUtilities::SplitPath(clipData.pClip->kAnimName.QString(), path, filename);
                    p->kClipName = BSFixedString(filename.c_str());
                }
            }
            spref->GetTransform(p->kWorldTransform);
            p->kWorldTransform = p->kWorldTransform * p->kOffset;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_UpdateCurrentWorldSpacePosition

// @f4 0x14080f830
namespace ns_BGSSynchronizedAnimationInstance_SetTransformDeltaSource {
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();
    unsigned uiWriterThread;
    volatile unsigned uiLockCount;
};
template<class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
template<class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    T* operator->() const { return pEntry; }
    T* pEntry;
};
template<unsigned N> class BSTSmallArrayHeapAllocator {
public:
    unsigned uiCapacity;
    union { void* pHeapBuffer; char cLocalBuffer[N]; }; // inline storage for N bytes of elements
};
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    void push_back(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(item);
    }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

class BSTransformDeltaEvent;
template<class T> class BSTEventSource;
template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
class BSIntrusiveRefCounted { public: unsigned int uiRefCount; };
class __declspec(align(16)) NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: NiPoint4 m_pEntry[3]; };
class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle { public: unsigned uiHandle; };
class TESObjectREFR;
template<class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR> RefrHandle;

class CFilter { public: uint16_t sCollisionLayer; uint16_t sGroup; };
class hknpCharacterState { public: enum hknpCharacterStateType { kUnknown }; };
class hknpCharacterContext { public: hknpCharacterState::hknpCharacterStateType getState() const; };
class bhkNPCollisionObject { public: CFilter GetCollisionFilterInfo() const; };
class bhkCharacterController : public bhkNPCollisionObject {
public:
    uint64_t uiUnknown08[84]; // layout of the leading members unknown
    hknpCharacterContext context;
    uint64_t uiUnknown2A8[11]; // layout unknown
    uint32_t uiUnknown300;
    uint32_t uiUnknown304;
};
class TESObjectREFR { public: RefrHandle GetHandle(); };
class Actor : public TESObjectREFR { public: bhkCharacterController* GetCharController() const; };

struct CharacterData {
    NiTransform uiUnknown00, uiUnknown40, uiUnknown80, uiUnknownC0; // meaning unknown
    BSFixedString uiUnknown100; // meaning unknown
    RefrHandle hRefr;
    BSTArray<BSTEventSource<BSTransformDeltaEvent>*> Sources;
    BSFixedString uiUnknown128; // meaning unknown
    unsigned uiUnknown130, uiUnknown134, uiCollisionFilterInfo, uiCharacterState, uiUnknown140; // meaning unknown
};
class BGSSynchronizedAnimationInstance : public BSTEventSink<BSTransformDeltaEvent>, public BSIntrusiveRefCounted {
public:
    typedef BSTArray<CharacterData, BSTArrayHeapAllocator> CharacterArray;
    void SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource);
    BSTArray<CharacterData, BSTArrayHeapAllocator> CurSceneCharactersA;
    BSTArray<unsigned, BSTSmallArrayHeapAllocator<8> > AllSceneCharactersA;
    BSReadWriteLock CharacterALock;
};

// src: PC_PDB_2019 0x14080f830
void BGSSynchronizedAnimationInstance::SetTransformDeltaSource(Actor& arActor, BSTEventSource<BSTransformDeltaEvent>* apSource)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(CharacterALock);
    for (CharacterArray::iterator it = CurSceneCharactersA.begin(), end = CurSceneCharactersA.end(); it != end; ++it) {
        if (arActor.GetHandle().uiHandle == it->hRefr.uiHandle) {
            it->Sources.push_back(apSource);
            bhkCharacterController* pController = arActor.GetCharController();
            if (pController) {
                it->uiCollisionFilterInfo = pController->GetCollisionFilterInfo().sGroup;
                it->uiCharacterState = pController->context.getState();
                pController->uiUnknown300 &= 0xF9FFFFFF;
                pController->uiUnknown304 = 6;
            }
            break;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_SetTransformDeltaSource

// @f4 0x1408102b0
namespace ns_BGSSynchronizedAnimationInstance_ProcessEvent {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  void Set(float vx, float vy, float vz, float vw) {
    x = vx;
    y = vy;
    z = vz;
    w = vw;
  }
  NiPoint4 &operator=(const NiPoint4 &r) {
    Set(r.x, r.y, r.z, r.w);
    return *this;
  }
};
struct NiTransform {
  NiPoint4 rotation[3];
  NiPoint3 translate;
  float scale;
};
class BSTransformDeltaEvent {
public:
  NiTransform delta;
};
template <class T> class BSTEventSource;
enum BSEventNotifyControl { Continue, Stop };
class BSReadWriteLock {
public:
  unsigned writer, state;
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
class ReadGuard {
  BSReadWriteLock *lock;

public:
  ReadGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class AIProcess;
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  long count;
  void release() {
    long remaining = _InterlockedDecrement(&count);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  char formData[0x1a];
  unsigned char formType;
  HandleBase handle;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};
struct RefPtr {
  TESObjectREFR *ref;
  RefPtr() : ref(0) {}
  ~RefPtr() {
    if (ref)
      ref->handle.release();
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned &, TESObjectREFR *&);
extern void AIProcess_SetAnimationGraphDelta(AIProcess *, const NiPoint3 &, float);
extern float appTimer_fDelta;
template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
  bool Contains(T value) const {
    for (unsigned i = 0; i < size; ++i)
      if (entries()[i] == value)
        return true;
    return false;
  }
};
struct CharacterData {
  NiTransform InitialMarkMS, CurrentOffsetMS, CurrentTransWS, UpdateDelta;
  const char *sEventName;
  unsigned hRefr;
  SceneArray<BSTEventSource<BSTransformDeltaEvent> *> DeltaTransformSourceA;
  char remainingState[40];
};
class BGSSynchronizedAnimationInstance {
public:
  char eventSinkAndRefCount[8];
  SceneArray<CharacterData> CurSceneCharactersA;
  char AllSceneCharactersA[24];
  BSReadWriteLock CharacterALock;
  char timingAndSceneState[104];
  long uiProcessEventsLockCount;

private:
  virtual BSEventNotifyControl
  ProcessEvent(const BSTransformDeltaEvent &,
               BSTEventSource<BSTransformDeltaEvent> *);
};
extern void BGSSynchronizedAnimationInstance_MoveActors(BGSSynchronizedAnimationInstance *);
// src: PC_PDB_2019 0x1408102b0
BSEventNotifyControl BGSSynchronizedAnimationInstance::ProcessEvent(
    const BSTransformDeltaEvent &arEvt,
    BSTEventSource<BSTransformDeltaEvent> *apSource) {
  bool moveActors = false;
  {
    ReadGuard guard(CharacterALock);
    CharacterData *current = CurSceneCharactersA.begin();
    CharacterData *end = CurSceneCharactersA.end();
    for (; current != end; ++current) {
      CharacterData &character = *current;
      if (character.DeltaTransformSourceA.Contains(apSource)) {
        character.UpdateDelta = arEvt.delta;
        if (static_cast<unsigned>(_InterlockedIncrement(
                &uiProcessEventsLockCount)) == CurSceneCharactersA.size)
          moveActors = true;
        TESObjectREFR *resolved = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(character.hRefr, resolved);
        RefPtr owner;
        owner.ref = resolved;
        TESObjectREFR *spref = owner.ref;
        if (spref) {
          Actor *actor =
              spref->formType == 65 ? static_cast<Actor *>(spref) : 0;
          if (actor && actor->currentProcess)
            AIProcess_SetAnimationGraphDelta(actor->currentProcess, arEvt.delta.translate,
                          appTimer_fDelta);
        }
      }
    }
  }
  if (moveActors)
    BGSSynchronizedAnimationInstance_MoveActors(this);
  return Continue;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_ProcessEvent

// @f4 0x140810500
namespace ns_BGSSynchronizedAnimationManager_ctor {
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_73;
template<class T>class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Buffer>class BSTSDMTraits {public:typedef T value_type;};
template<class Traits>class BSTSingletonSDMBase:public Traits,public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T,template<class>class Op>class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {
public:BSTSingletonSDM(){BSTSingletonSDMBase_pinstanceS_73=static_cast<T*>(this);}
};
struct AnimationDataSetupEvent;struct AnimationDataCleanupEvent;
template<class E>class BSTEventSink {public:virtual ~BSTEventSink();};
template<class E>class BSTEventSource {
public:unsigned char eventSourceState[88];void RegisterSink(BSTEventSink<E>*);
};
class BSTGlobalEvent {
public:
    class KillSDMEventSource {};
    template<class E>class EventSource {
    public:EventSource(KillSDMEventSource*);unsigned char eventHeader[16];BSTEventSource<E> source;
    };
    unsigned char globalState[16];KillSDMEventSource killSource;
};
template<>class BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> {
public:EventSource(void*);unsigned char eventHeader[16];BSTEventSource<AnimationDataCleanupEvent> source;
};
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTSingletonSDMBase_pinstanceS_10;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_11;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_2[],BSTSingletonSDMOpStaticBuffer_cBuffer_3[];
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class Allocator>class ArrayAllocatorInit:public Allocator {public:ArrayAllocatorInit(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayCountInit:public BSTArrayBase {public:ArrayCountInit(){BSTArrayBase_ctor(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorInit<Allocator>,public ArrayCountInit {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class BGSSynchronizedAnimationInstance;
class BSReadWriteLock {public:unsigned int uiWriterThread;volatile unsigned int uiLock;BSReadWriteLock();};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
class BGSSynchronizedAnimationManager:public BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    virtual ~BGSSynchronizedAnimationManager();
    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance>,BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;int AtomicSyncLock;InitializedSpinLock InternalsLock;
    BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810500
BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager() {
    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* setup=BSTSingletonSDMBase_pinstanceS_10;
    if(!setup) {
        setup=new(BSTSingletonSDMOpStaticBuffer_cBuffer_2)BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&BSTSingletonSDMBase_pinstanceS_8->killSource);
        BSTSingletonSDMBase_pinstanceS_10=setup;
    }
    setup->source.RegisterSink(this);
    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* cleanup=BSTSingletonSDMBase_pinstanceS_11;
    if(!cleanup) {
        cleanup=new(BSTSingletonSDMOpStaticBuffer_cBuffer_3)BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&BSTSingletonSDMBase_pinstanceS_8->killSource);
        BSTSingletonSDMBase_pinstanceS_11=cleanup;
    }
    cleanup->source.RegisterSink(this);
}
}   // namespace ns_BGSSynchronizedAnimationManager_ctor

// @f4 0x140810600
namespace ns_BGSSynchronizedAnimationManager_dtor {
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {};
};
extern char *BSTSingletonSDMBase_pinstanceS_10, *BSTSingletonSDMBase_pinstanceS_11;
extern void BSTEventSource_AnimationDataSetupEvent_UnregisterSink(void *, void *), BSTEventSource_AnimationDataCleanupEvent_UnregisterSink(void *, void *);
extern void BSTArrayBase_dtor(BSTArrayBase *),
    BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
struct Instance {
  virtual ~Instance();
  volatile long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
};
struct InstancePtr {
  Instance *ptr;
  void Reset() {
    Instance *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~InstancePtr() {
    Instance *old = ptr;
    if (old)
      old->Release();
  }
};
struct IteratorBase {
  ~IteratorBase() {}
};
struct ArrayIterator : IteratorBase {
  InstancePtr *p;
  InstancePtr &operator*() const { return *p; }
  bool operator!=(const ArrayIterator &other) const { return p != other.p; }
  void operator++() { ++p; }
  explicit ArrayIterator(InstancePtr *q) : p(q) {}
};
struct Instances : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator begin() {
    InstancePtr *p = 0;
    if (size)
      p = static_cast<InstancePtr *>(data);
    return ArrayIterator(p);
  }
  ArrayIterator end() {
    return ArrayIterator(!size ? 0 : static_cast<InstancePtr *>(data) + size);
  }
  ~Instances() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  void Clear() {
    InstancePtr *p = static_cast<InstancePtr *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~InstancePtr();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
extern Instances DeferredSceneRemovalA_2;
struct SubgraphIdentifier {
  unsigned __int64 value;
};
class SyncData;
extern void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(const SubgraphIdentifier &, SyncData *const &);
struct SyncEntry {
  SubgraphIdentifier key;
  SyncData *value;
  SyncEntry *next;
};
struct Scene {
  char arena[0x40];
  char table[40];
};
extern void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(void *), BSTObjectArena_Clear_BGSSynchronizedAnimationManager(void *, bool);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *),
    MemoryManager_Deallocate(void *, void *, bool);
inline void freeStorage(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}
struct SceneEntry {
  unsigned __int64 key;
  Scene *value;
  SceneEntry *next;
};
extern unsigned SyncAnimData_uiSize, SyncAnimData_uiFree, SyncAnimData_uiLastFree, SyncDataA_uiSize;
struct FreeSlots {
  unsigned count, index;
};
extern FreeSlots SyncDataA_uiFree;
extern SyncEntry *SyncAnimData_pTable;
extern SceneEntry *SyncDataA_pTable;
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_73;
struct Singleton {
  ~Singleton() { BSTSingletonSDMBase_pinstanceS_73 = 0; }
};
class BGSSynchronizedAnimationManager
    : public Singleton,
      public BSTEventSink<AnimationDataSetupEvent>,
      public BSTEventSink<AnimationDataCleanupEvent> {
public:
  void *singleton;
  Instances CurrentSynchAnimA;
  virtual ~BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810600
BGSSynchronizedAnimationManager::~BGSSynchronizedAnimationManager() {
  if (BSTSingletonSDMBase_pinstanceS_10)
    BSTEventSource_AnimationDataSetupEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_10 + 16,
                  static_cast<BSTEventSink<AnimationDataSetupEvent> *>(this));
  if (BSTSingletonSDMBase_pinstanceS_11)
    BSTEventSource_AnimationDataCleanupEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_11 + 16,
                  static_cast<BSTEventSink<AnimationDataCleanupEvent> *>(this));
  for (auto &p : CurrentSynchAnimA)
    p.Reset();
  CurrentSynchAnimA.Clear();
  DeferredSceneRemovalA_2.Clear();
  SyncEntry *sync = SyncAnimData_pTable;
  if (sync) {
    for (unsigned n = SyncAnimData_uiSize; n; ++sync) {
      --n;
      if (sync->next) {
        BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(sync->key, sync->value);
        sync->next = 0;
      }
    }
  } else
    SyncAnimData_uiSize = 0;
  SyncAnimData_uiFree = SyncAnimData_uiSize;
  SyncAnimData_uiLastFree = SyncAnimData_uiSize;
  SceneEntry *entry = SyncDataA_pTable;
  if (entry) {
    for (unsigned n = SyncDataA_uiSize; n; ++entry) {
      --n;
      if (entry->next) {
        Scene *scene = entry->value;
        if (scene) {
          BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(scene->table);
          BSTObjectArena_Clear_BGSSynchronizedAnimationManager(scene, true);
          freeStorage(scene);
        }
        entry->next = 0;
      }
    }
    freeStorage(SyncDataA_pTable);
    SyncDataA_pTable = 0;
  }
  SyncDataA_uiSize = 0;
  SyncDataA_uiFree.count = SyncDataA_uiFree.index = 0;
}
}   // namespace ns_BGSSynchronizedAnimationManager_dtor

// @f4 0x140811490
namespace ns_BGSSynchronizedAnimationManager_ProcessesScenes {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class RefCounted
{
public:
    virtual ~RefCounted();
    volatile long refCount;     // 0x08
};

struct Predicate
{
    Predicate() throw() {}
};

void BSTArray_ConditionalRemove_lambda_78923bfc_bool(void* apArray, const Predicate& apPredicate, int aiFlags);

extern BSTArrayHeapAllocator DeferredSceneRemovalA_2;
extern uint32_t DeferredSceneRemovalA_iSize;

struct BGSSynchronizedAnimationManager
{
    void ProcessesScenes();

    char pad00[0x18];
    char CurrentSynchAnimA[0x18];       // 0x18
    BSReadWriteLock SynchAnimALock;     // 0x30
};

// src: PC_PDB_2019 0x140811490
void BGSSynchronizedAnimationManager::ProcessesScenes()
{
    BSAutoWriteLock guard(&SynchAnimALock);
    BSTArray_ConditionalRemove_lambda_78923bfc_bool(CurrentSynchAnimA, Predicate(), 0);
    RefCounted** it = (RefCounted**)DeferredSceneRemovalA_2.data;
    if (it)
    {
        if (DeferredSceneRemovalA_iSize)
        {
            uint64_t n = DeferredSceneRemovalA_iSize;
            do
            {
                RefCounted* p = *it;
                if (p && _InterlockedDecrement(&p->refCount) == 0)
                    delete p;
                ++it;
                --n;
            } while (n);
        }
        DeferredSceneRemovalA_2.Deallocate();
        DeferredSceneRemovalA_iSize = 0;
    }
}
}   // namespace ns_BGSSynchronizedAnimationManager_ProcessesScenes

// @f4 0x140811540
namespace ns_BGSSynchronizedAnimationManager_IsSynchronizedEvent {
class BSFixedString
{
public:
    ~BSFixedString();

private:
    const char* value;
};

struct SubgraphIdentifier
{
    uint64_t value;
};

struct BGSBehaviorRootData
{
    BSFixedString behavior;
    BSFixedString root;
    SubgraphIdentifier identifier;
    bool hasDependencies;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The common array header leaves the out-of-line base lifecycle and reserve undeclared.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
    unsigned int count, unsigned int elementSize);

template <class T> class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }

    ~BSScrapArray()
    {
        if (data) {
            if (size) {
                T* items = static_cast<T*>(data);
                size_t count = size;
                do {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool InitialReserve(unsigned int count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return BSTArrayBase_InitialReserve(this, allocator, count, sizeof(T));
    }

    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }
};

static_assert(sizeof(BGSBehaviorRootData) == 0x20, "Behavior root layout");
static_assert(sizeof(BSScrapArray<BGSBehaviorRootData>) == 0x20, "Scrap array layout");

class TESObjectREFR
{
public:
    bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& roots) const
    {
        return vtable->getBehaviorRootData(this, firstPerson, roots);
    }

private:
    struct PrimaryVTable
    {
        void (*otherMethods[0x4b8 / sizeof(void*)])();
        bool (*getBehaviorRootData)(const TESObjectREFR*, bool, BSScrapArray<BGSBehaviorRootData>&);
    };
    const PrimaryVTable* vtable;
};

extern "C" __declspec(thread) unsigned int etMemContextS_2;

enum MemoryContext { kSynchronizedAnimationContext = 0x73 };

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS_2 = previous;
    }

private:
    unsigned int previous;
};

bool IsSyncEvent(const SubgraphIdentifier& identifier, const BSFixedString& event);

class BGSSynchronizedAnimationManager
{
public:
    bool IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event);
};

// src: PC_PDB_2019 0x140811540
bool BGSSynchronizedAnimationManager::IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event)
{
    ScopedMemoryContext context(kSynchronizedAnimationContext);
    bool synchronized = false;
    if (reference) {
        BSScrapArray<BGSBehaviorRootData> roots;
        roots.InitialReserve(5);
        reference->GetBehaviorRootData(false, roots);
        for (unsigned int i = 0; i < roots.GetSize() && !synchronized; ++i) {
            const BGSBehaviorRootData* data = roots.GetData();
            const SubgraphIdentifier BGSBehaviorRootData::* member = &BGSBehaviorRootData::identifier;
            synchronized = IsSyncEvent(data[i].*member, event);
        }
    }
    return synchronized;
}
}   // namespace ns_BGSSynchronizedAnimationManager_IsSynchronizedEvent

// @f4 0x140811690
namespace ns_BGSSynchronizedAnimationManager_FindSceneCharacters {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void GetCharacters(BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811690
bool BGSSynchronizedAnimationManager::FindSceneCharacters(BSPointerHandle<TESObjectREFR> ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR> >& arCharacters) const
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, false)) {
			(*pIter)->GetCharacters(arCharacters);
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationManager_FindSceneCharacters

// @f4 0x140811750
namespace ns_BGSSynchronizedAnimationManager_PrintDebugText {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_21_5_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// src: PC_PDB_2019 (class IDebugText, 8 bytes: vtable only). Only the slot used here (+0x30) is known;
// the other slots are stand-ins.
class IDebugText
{
public:
	virtual ~IDebugText();
	virtual void Unk_08();
	virtual void Unk_10();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void Unk_28();
	virtual void PrintLine(int aiIndent, int aiLines, const char* apFormat, ...);   // 30 (printf-style)
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	void PrintDebugText(IDebugText& arText) const;
};


template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR> ahRef) const;
	void PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811750
void BGSSynchronizedAnimationManager::PrintDebugText(IDebugText& arText, BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	if (!CurrentSynchAnimA.IsEmpty() && (ahRef == BSUntypedPointerHandle_21_5_hNull || IsReferenceInSynchronizedScene(ahRef))) {
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
		BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
		for (; pIter != pEnd; ++pIter) {
			if (ahRef == BSUntypedPointerHandle_21_5_hNull || (*pIter)->ContainsCharacterRefr(ahRef, false)) {
				(*pIter)->PrintDebugText(arText);
				arText.PrintLine(0, 1, "");
			}
		}
	} else {
		arText.PrintLine(0, 1, "No Synchronized Animations currently active!");
	}
}
}   // namespace ns_BGSSynchronizedAnimationManager_PrintDebugText

// @f4 0x140811920
namespace ns_BGSSynchronizedAnimationManager_PlayerSwitchedBehaviorGraphs {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool PlayerSwitchedBehaviorGraphs(Actor& arPlayer);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811920
bool BGSSynchronizedAnimationManager::PlayerSwitchedBehaviorGraphs(Actor& arPlayer)
{
	bool bResult = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arPlayer.GetHandle(), false)) {
			bResult = (*pIter)->PlayerSwitchedBehaviorGraphs(arPlayer);
			break;
		}
	}
	return bResult;
}
}   // namespace ns_BGSSynchronizedAnimationManager_PlayerSwitchedBehaviorGraphs

// @f4 0x1408119e0
namespace ns_BGSSynchronizedAnimationManager_FlagActorForEarlyExit {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class TESObjectREFR
{
public:
	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

// One synchronized character of an instance (0x150 bytes): only its reference handle and early-exit flag are known.
struct SyncAnimCharacter
{
	char pad000[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
	char pad10C[0x38];
	bool bEarlyExit;                        // 0x144 (name guessed)
	char pad145[0xB];
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);

	char pad00[0x10];
	BSTArray<SyncAnimCharacter> CharactersA;   // 0x10
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	void FlagActorForEarlyExit(Actor& arActor);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x1408119e0
void BGSSynchronizedAnimationManager::FlagActorForEarlyExit(Actor& arActor)
{
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(arActor.GetHandle(), false)) {
			BSTArray<SyncAnimCharacter>& rCharacters = (*pIter)->CharactersA;
			BSTArray<SyncAnimCharacter>::iterator pCharIter = rCharacters.begin();
			BSTArray<SyncAnimCharacter>::iterator pCharEnd = rCharacters.end();
			for (; pCharIter != pCharEnd; ++pCharIter) {
				if (arActor.GetHandle() == pCharIter->hRef) {
					pCharIter->bEarlyExit = true;
					break;
				}
			}
		}
	}
}
}   // namespace ns_BGSSynchronizedAnimationManager_FlagActorForEarlyExit

// @f4 0x140811e50
namespace ns_BGSSynchronizedAnimationManager_DisableSynchronizationForReference {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForWrite();
	void UnlockWrite();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy>)
template <class T>
struct BSAutoLockWriteLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForWrite(); }
	static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}

	uint32_t iHandle;
};

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef);

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811e50
bool BGSSynchronizedAnimationManager::DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR> ahRef)
{
	bool bFound = false;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if ((*pIter)->ContainsCharacterRefr(ahRef, true)) {
			bFound = true;
			break;
		}
	}
	return bFound;
}
}   // namespace ns_BGSSynchronizedAnimationManager_DisableSynchronizationForReference

// @f4 0x140811f00
namespace ns_BGSSynchronizedAnimationManager_GetLeadForSceneContaining {
// src: PC_PDB_2019 (class BSReadWriteLock, 8 bytes: the writing thread's id, then the lock count).
class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiWriterThread;
	volatile uint32_t uiLockCount;
};

// src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSAutoLockReadLockPolicy>)
template <class T>
struct BSAutoLockReadLockPolicy
{
	static void Lock(T& arLock) { arLock.LockForRead(); }
	static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() {}
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }
	bool operator!=(const BSUntypedPointerHandle& arOther) const { return iHandle != arOther.iHandle; }

	uint32_t iHandle;
};

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // the invalid handle

class TESObjectREFR;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle() : H(BSUntypedPointerHandle_21_5_hNull) {}
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pObject; }
	operator T*() const { return pObject; }

	T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};
	class const_iterator {
	public:
		const_iterator(const T* ap) : p(ap) {}
		const T& operator*() const { return *p; }
		const T* operator->() const { return p; }
		const_iterator& operator++() { ++p; return *this; }
		bool operator!=(const const_iterator& o) const { return p != o.p; }
		const T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
	const_iterator begin() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data); }
	const_iterator end() const { return const_iterator(IsEmpty() ? 0 : (const T*)this->data + QSize()); }
};

// The object the instance's lead pointer refers to: only its reference handle (+0x108) is known.
struct SyncAnimLead
{
	char pad00[0x108];
	BSPointerHandle<TESObjectREFR> hRef;   // 0x108
};

class BGSSynchronizedAnimationInstance
{
public:
	bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR> ahRef, bool abCheck);
	const BSPointerHandle<TESObjectREFR>& GetLead() const
	{
		return pLead ? pLead->hRef : static_cast<const BSPointerHandle<TESObjectREFR>&>(BSUntypedPointerHandle_21_5_hNull);
	}

	char pad00[0x48];
	SyncAnimLead* pLead;   // 0x48
};

template <class T, class P> class BSTSingletonSDM { char pad[8]; };
struct BSTSingletonSDMOpStaticBuffer;
template <class E> class BSTEventSink { public: virtual ~BSTEventSink(); };
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;

class BGSSynchronizedAnimationManager :
	public BSTEventSink<AnimationDataSetupEvent>,
	public BSTEventSink<AnimationDataCleanupEvent>,
	public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
	BSPointerHandle<TESObjectREFR> GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const;

	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> > CurrentSynchAnimA;  // 0x18
	mutable BSReadWriteLock SynchAnimALock;                                                 // 0x30
	int AtomicSyncLock;                                                             // 0x38
	BSSpinLock InternalsLock;                                                       // 0x3C
};

// src: PC_PDB_2019 0x140811f00
BSPointerHandle<TESObjectREFR> BGSSynchronizedAnimationManager::GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR> ahRef) const
{
	BSPointerHandle<TESObjectREFR> hLead;
	BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(SynchAnimALock);
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pIter = CurrentSynchAnimA.begin();
	BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance> >::const_iterator pEnd = CurrentSynchAnimA.end();
	for (; pIter != pEnd; ++pIter) {
		if (*pIter && (*pIter)->ContainsCharacterRefr(ahRef, false)) {
			hLead = (*pIter)->GetLead();
			if (hLead != BSUntypedPointerHandle_21_5_hNull) {
				break;
			}
		}
	}
	return hLead;
}
}   // namespace ns_BGSSynchronizedAnimationManager_GetLeadForSceneContaining

// @f4 0x140817500
namespace ns_BSTObjectArena_dtor_BGSSynchronizedAnimationManager_2 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* block) { heap->Deallocate(block); }
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// A transform: rotation, translation and scale (64 bytes, 16-byte aligned).  src: reasoned
struct __declspec(align(16)) NiTransform {
    float data[16];
};

namespace BGSSynchronizedAnimationManager {
    // What a synchronized scene event carries.  src: PC_PDB_2019
    struct SceneEventData {
        NiTransform Offset;
        unsigned int uiLinkCRC;
        BSFixedString BehaviorGraphName;
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140817500
template <>
BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_BGSSynchronizedAnimationManager_2

// @f4 0x140819430
namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager_3 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// A transform: rotation, translation and scale (64 bytes, 16-byte aligned).  src: reasoned
struct __declspec(align(16)) NiTransform {
    float data[16];
};

namespace BGSSynchronizedAnimationManager {
    // What a synchronized scene event carries.  src: PC_PDB_2019
    struct SceneEventData {
        NiTransform Offset;
        unsigned int uiLinkCRC;
        BSFixedString BehaviorGraphName;
    };
}

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140819430
template <>
void BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool freePages)
{
    while (size) {
        front->~BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager_3

// @f4 0x142a6c6c0
namespace ns_init_bDisplayMarkWarningS {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace ns_init_bDisplayMarkWarningS

// @f4 0x142bc29c0
namespace ns_atexit_bDisplayMarkWarningS {
// src: PC_PDB_2019 0x142a6c6c0: bDisplayMarkWarningS. One definition, two functions: its dynamic initializer 0x142a6c6c0 and its atexit
// destructor 0x142bc29c0.
SettingT<INISettingCollection> bDisplayMarkWarningS("bDisplayMarkWarning:Animation", false);
}   // namespace ns_atexit_bDisplayMarkWarningS

// @f4 0x142bc2a00
namespace ns_atexit_fMaxTimeToMarkSecS {
// src: PC_PDB_2019 0x142a6c780: fMaxTimeToMarkSecS. One definition, two functions: its dynamic initializer 0x142a6c780 and its atexit
// destructor 0x142bc2a00.
SettingT<INISettingCollection> fMaxTimeToMarkSecS("fMaxTimeToMarkSec:Animation", 3.0f);
}   // namespace ns_atexit_fMaxTimeToMarkSecS
