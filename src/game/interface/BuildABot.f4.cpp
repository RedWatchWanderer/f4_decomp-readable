// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x1409e89c0
namespace ns_BuildABot_VATSHighlightUtils_SetHightlightedAvObject {
class MemoryManager;

// The game's heap and its initialization state (no symbols yet).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
		{
			UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
		}
		return MemoryManager_Instance_cbuffer;
	}

	void* Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAligned);
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apMemory, unsigned int* apState);
};

class NiAVObject;

class VatsEffectTarget
{
public:
	VatsEffectTarget(NiAVObject* apObject);
	~VatsEffectTarget();

	void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
	void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	volatile long uiRefCount;
	unsigned char pad04[0xa8 - 4];
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	explicit BSTSmartPointer(T* apObject) : pObject(apObject)
	{
		if (pObject)
		{
			_InterlockedIncrement(&pObject->uiRefCount);
		}
	}
	~BSTSmartPointer()
	{
		T* object = pObject;
		if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
		{
			delete object;
		}
	}

	T* pObject;
};

class VatsEffectControl
{
public:
	static void Enable(bool abEnable, bool abImmediate);
	static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& arspTarget);
};

namespace BuildABot
{
	namespace VATSHighlightUtils
	{
		void SetHightlightedAvObject(NiAVObject* apObject);
	}
}

// src: PC_PDB_2019 0x1409e89c0
void BuildABot::VATSHighlightUtils::SetHightlightedAvObject(NiAVObject* apObject)
{
	VatsEffectControl::Enable(false, false);
	VatsEffectControl::AddTarget(BSTSmartPointer<VatsEffectTarget>(new VatsEffectTarget(apObject)));
}
}   // namespace ns_BuildABot_VATSHighlightUtils_SetHightlightedAvObject

// @f4 0x1409e8be0
namespace ns_BuildABot_VATSHighlightUtils_UpdateGeometry {
class NiAVObject;
class TESObjectREFR;
class BSExtraData;
class BGSObjectInstanceExtra;
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple() {}
  BSTTuple(const A &a, const B &b) : first(a), second(b) {}
};
typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  unsigned int uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
  unsigned owningThread;
  volatile unsigned lockCount;
};
class BSAutoReadLock {
public:
  explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  void *pHead;
  void *pTail;
  void *pFlags;
};
class ExtraDataList {
public:
  void *pRefCount;
  BaseExtraList kExtraData;
  mutable BSReadWriteLock kLock;
  BSExtraData *GetExtraData(unsigned char acType) const {
    BSAutoReadLock kLocker(kLock);
    return kExtraData.GetExtraData(acType);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  virtual void Form1(); virtual void Form2(); virtual void Form3(); virtual void Form4();
  virtual void Form5(); virtual void Form6(); virtual void Form7(); virtual void Form8();
  virtual void Form9(); virtual void Form10(); virtual void Form11(); virtual void Form12();
  virtual void Form13(); virtual void Form14(); virtual void Form15(); virtual void Form16();
  virtual void Form17(); virtual void Form18(); virtual void Form19(); virtual void Form20();
  virtual void Form21(); virtual void Form22(); virtual void Form23(); virtual void Form24();
  virtual void Form25(); virtual void Form26(); virtual void Form27(); virtual void Form28();
  virtual void Form29(); virtual void Form30(); virtual void Form31(); virtual void Form32();
  virtual void Form33(); virtual void Form34(); virtual void Form35(); virtual void Form36();
  virtual void Form37(); virtual void Form38(); virtual void Form39(); virtual void Form40();
  virtual void Form41(); virtual void Form42(); virtual void Form43(); virtual void Form44();
  virtual void Form45(); virtual void Form46(); virtual void Form47(); virtual void Form48();
  virtual void Form49(); virtual void Form50(); virtual void Form51(); virtual void Form52();
  virtual void Form53(); virtual void Form54(); virtual void Form55(); virtual void Form56();
  virtual void Form57(); virtual void Form58(); virtual void Form59(); virtual void Form60();
  virtual void Form61(); virtual void Form62(); virtual void Form63(); virtual void Form64();
  virtual void Form65(); virtual void Form66(); virtual void Form67(); virtual void Form68();
  virtual void Form69(); virtual void Form70(); virtual void Form71(); virtual void Form72();
  virtual void Form73(); virtual void Form74(); virtual void Form75(); virtual void Form76();
  virtual void Form77(); virtual void Form78(); virtual void Form79(); virtual void Form80();
  virtual void Form81(); virtual void Form82(); virtual void Form83(); virtual void Form84();
  virtual void Form85(); virtual void Form86(); virtual void Form87(); virtual void Form88();
  virtual void Form89(); virtual void Form90(); virtual void Form91(); virtual void Form92();
  virtual void Form93(); virtual void Form94(); virtual void Form95(); virtual void Form96();
  virtual void Form97(); virtual void Form98(); virtual void Form99(); virtual void Form100();
  virtual void Form101(); virtual void Form102(); virtual void Form103(); virtual void Form104();
  virtual void Form105(); virtual void Form106(); virtual void Form107(); virtual void Form108();
  virtual void Form109(); virtual void Form110(); virtual void Form111(); virtual void Form112();
  virtual void Form113(); virtual void Form114(); virtual void Form115(); virtual void Form116();
  virtual void Form117(); virtual void Form118(); virtual void Form119(); virtual void Form120();
  virtual void Form121(); virtual void Form122(); virtual void Form123(); virtual void Form124();
  virtual void Form125(); virtual void Form126(); virtual void Form127(); virtual void Form128();
  virtual void Form129(); virtual void Form130(); virtual void Form131(); virtual void Form132();
  virtual void Form133(); virtual void Form134(); virtual void Form135(); virtual void Form136();
  virtual void Form137(); virtual void Form138(); virtual void Form139();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual NiAVObject *Get3D() const;
  char refData[0x100 - 0x30];
  ExtraDataList *pExtraList;
};

template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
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

class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *heap;
  BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Alloc, unsigned N> class BSTObjectArena : public Alloc {
public:
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head;
  Page **appendLink;
  Page *tail;
  Page *freePages;
  T *back;
  T *front;
  unsigned count;
  BSTObjectArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0), count(0) {}
  ~BSTObjectArena() throw();
};
typedef BSTObjectArena<ModAndIndex, BSTObjectArenaScrapAlloc, 32> ModArena;

class BSScrapArrayAllocator {
public:
  ScrapHeap *pScrapHeap;
  void *pBuffer;
  unsigned uiAllocSize;
  BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
  void Deallocate() throw();
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    BSTArrayBase_ctor(this);
    struct Functor {
      const void *const *methods;
      BSScrapArrayAllocator *allocator;
    };
    Functor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (pBuffer) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

namespace BuildABot {
class ModTreeNode;
void CollectModsUnderNode(const ModTreeNode &arModNode, BSScrapArray<ModAndIndex> &arModAndIdxA) throw();
namespace VATSHighlightUtils {
void ClearHighlightedMod() throw();
bool UpdateGeometry(const BGSMod::Attachment::Mod *apSelectedMod, unsigned char ucModIndex);
}
} // namespace BuildABot

struct ExcludedModTable {
  unsigned pad0;
  unsigned capacity;
  unsigned freeCount;
  bool empty() const { return capacity - freeCount == 0; }
};
extern ExcludedModTable BuildABot_SelectionExcludedMods_at_8;
extern ObjectRefHandle BuildABot_hBuildRobot;
extern BuildABot::ModTreeNode *BuildABot_pModRootNode;

struct ExcludeCurrentMods {
  BSScrapArray<ModAndIndex> &currentModsAndIndx;
  ModArena &selectionExcludedMods;
  ExcludeCurrentMods(BSScrapArray<ModAndIndex> &arModAndIdxA, ModArena &arExcluded)
      : currentModsAndIndx(arModAndIdxA), selectionExcludedMods(arExcluded) {}
};
struct ExcludeCurrentModsRef {
  const ExcludeCurrentMods *functor;
  ExcludeCurrentModsRef(const ExcludeCurrentMods &arFunctor) : functor(&arFunctor) {}
};
extern void BSTScatterTableBase_ForEachImpl_BuildABot(ExcludedModTable *, const ExcludeCurrentModsRef &) throw();

struct HighlightModGeometry {
  ModAndIndex mod;
  BGSObjectInstanceExtra *extra;
  bool *geometryHighlighted;
  ModArena *selectionExcludedMods;
  HighlightModGeometry(const BGSMod::Attachment::Mod *apMod, unsigned char ucIndex,
                       BGSObjectInstanceExtra *apExtra, bool &arHighlighted, ModArena &arExcluded)
      : mod(apMod, ucIndex), extra(apExtra), geometryHighlighted(&arHighlighted), selectionExcludedMods(&arExcluded) {}
};
extern void BSVisit_TraverseScenegraphGeometries_lambda_87b840ec(NiAVObject *, const HighlightModGeometry &) throw();

// src: PC_PDB_2019 0x1409e8be0
bool BuildABot::VATSHighlightUtils::UpdateGeometry(const BGSMod::Attachment::Mod *apSelectedMod,
                                                   unsigned char ucModIndex) {
  bool geometryHighlighted = false;
  ClearHighlightedMod();
  NiPointer<TESObjectREFR> sprobot;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
      ObjectRefHandle(BuildABot_hBuildRobot), sprobot);
  BGSObjectInstanceExtra *extra =
      reinterpret_cast<BGSObjectInstanceExtra *>(sprobot->pExtraList->GetExtraData(0x35));
  ModArena selectionExcludedMods;
  if (!BuildABot_SelectionExcludedMods_at_8.empty()) {
    BSScrapArray<ModAndIndex> currentModsAndIndx(20);
    CollectModsUnderNode(*BuildABot_pModRootNode, currentModsAndIndx);
    BSTScatterTableBase_ForEachImpl_BuildABot(&BuildABot_SelectionExcludedMods_at_8,
                  ExcludeCurrentModsRef(ExcludeCurrentMods(currentModsAndIndx, selectionExcludedMods)));
  }
  BSVisit_TraverseScenegraphGeometries_lambda_87b840ec(sprobot->Get3D(), HighlightModGeometry(apSelectedMod, ucModIndex, extra,
                                                        geometryHighlighted, selectionExcludedMods));
  return geometryHighlighted;
}
}   // namespace ns_BuildABot_VATSHighlightUtils_UpdateGeometry

// @f4 0x1409eb680
namespace ns_BuildABot_UpdateRobotAndModTreeSelection {
class BGSInventoryList;
class BGSObjectInstanceExtra;
class BSExtraData;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
struct LOADED_REF_DATA;

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t owningThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t type) const;

private:
    BSExtraData* head;
    BSExtraData** tail;
    uint8_t* presenceBits;
};

// src: reasoned from the scoped read lock in the extra-data lookup.
template <class T>
struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019, with layout inferred from the extra-data lookup.
class ExtraDataList
{
public:
    uint32_t refCount;
    BaseExtraList extraData;
    mutable BSReadWriteLock lock;

    BSExtraData* GetExtraData(uint8_t type) const
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> readLock(lock);
        return extraData.GetExtraData(type);
    }
};

class BSHandleRefObject
{
protected:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }

template <class Event>
class BSTEventSink
{
protected:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
protected:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
protected:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
protected:
    virtual ~ActorValueOwner();
};

// src: reasoned from the event source size and its listener lists.
template <class Event>
class BSTEventSource
{
    struct ListenerList : BSTArrayHeapAllocator, BSTArrayBase {};

    ListenerList sinks;
    ListenerList pendingRegisters;
    ListenerList pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

// src: modding community for the reference's base object, rotation, and position.
struct OBJ_REFR
{
    struct Coordinates
    {
        float x;
        float y;
        float z;
    };

    TESBoundObject* objectReference;
    Coordinates angle;
    Coordinates location;
    void* unresolvedReferenceData;
    void* unresolvedReferenceState;
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

namespace BuildABot
{
    // src: reasoned from the state passed to the mod-index visitor.
    struct UpdateModSelection
    {
        BGSObjectInstanceExtra*& robotInstance;
        BGSObjectInstanceExtra*& selectedInstance;
        bool& modTreeChanged;
    };

    struct MatchModSelection
    {
        bool& foundMod;
        const UpdateModSelection& updateSelection;
    };

    struct VisitSelectedMod
    {
        const MatchModSelection& matchSelection;
    };

    enum { kObjectInstanceExtra = 0x35 };
    bool UpdateRobotAndModTreeSelection(TESObjectREFR& arRobot, BGSObjectInstanceExtra* apObjectInstanceExtra);
}

extern const void* BuildABot_pModRootNode;

// BGSObjectInstanceExtra::ForEachModIndexData for the selection visitor.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(const BGSObjectInstanceExtra* instance,
                   const BuildABot::VisitSelectedMod& visitor);

// src: PC_PDB_2019 0x1409eb680
bool BuildABot::UpdateRobotAndModTreeSelection(TESObjectREFR& arRobot,
                                              BGSObjectInstanceExtra* apObjectInstanceExtra)
{
    bool modTreeChanged = false;
    if (apObjectInstanceExtra && BuildABot_pModRootNode)
    {
        BGSObjectInstanceExtra* probotObjectInstanceExtra =
            reinterpret_cast<BGSObjectInstanceExtra*>(arRobot.spExtraList->GetExtraData(kObjectInstanceExtra));

        const UpdateModSelection updateSelection = {
            probotObjectInstanceExtra, apObjectInstanceExtra, modTreeChanged
        };
        bool foundMod = false;
        const MatchModSelection matchSelection = { foundMod, updateSelection };
        const VisitSelectedMod visitor = { matchSelection };
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_6698172e(apObjectInstanceExtra, visitor);
        return modTreeChanged;
    }
    return false;
}
}   // namespace ns_BuildABot_UpdateRobotAndModTreeSelection

// @f4 0x1409eb8a0
namespace ns_BuildABot_DetachMod3d {
struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};
struct NiAVObject;
struct NiNode {
  void **methods;
  void detach(NiAVObject *child) {
    typedef void (*Detach)(NiNode *, NiAVObject *);
    reinterpret_cast<Detach>(methods[61])(this, child);
  }
};
struct NiAVObject {
  char base[0x28];
  NiNode *parent;
};
struct BSFadeNode {
  void UpdateGeomArray(int);
};
struct ChunkQueue_1409f2ab0 : ChunkQueue<NiAVObject *> {
  ~ChunkQueue_1409f2ab0();
};
struct ChunkQueue_1409f2980 : ChunkQueue<BSFadeNode *> {
  ~ChunkQueue_1409f2980();
};
class BGSObjectInstanceExtra;
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
namespace BuildABot {
typedef BSTTuple<const BGSMod::Attachment::Mod *, unsigned char> ModAndIndex;
struct CollectModNodes {
  BGSObjectInstanceExtra *&extra;
  const ModAndIndex &mod;
  ChunkQueue_1409f2ab0 &geometry;
  ChunkQueue_1409f2980 &fadeNodes;
};
void BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f(NiAVObject *, const CollectModNodes &);
// src: PC_PDB_2019 0x1409eb8a0
void DetachMod3d(NiAVObject *ap3d,
                 BGSObjectInstanceExtra *apObjectInstanceExtra,
                 const ModAndIndex &arModAndIdx) {
  ChunkQueue_1409f2ab0 modGeomA;
  ChunkQueue_1409f2980 fadeNodeA;
  {
    CollectModNodes visitor = {apObjectInstanceExtra, arModAndIdx, modGeomA,
                               fadeNodeA};
    BSVisit_TraverseScenegraphAVObjects_lambda_0d46497f(ap3d, visitor);
  }
  for (NiAVObject *object : modGeomA) {
    if (object->parent)
      object->parent->detach(object);
  }
  for (BSFadeNode *node : fadeNodeA)
    node->UpdateGeomArray(-1);
}
} // namespace BuildABot
}   // namespace ns_BuildABot_DetachMod3d

// @f4 0x1409ecf00
namespace ns_BuildABot_QueuePreviewMod {
class BSExtraData;
class BaseExtraList;
class TBO_InstanceData;
class ActorValueInfo;

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BSAutoReadLock;
class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const;
  char data[0x18];
};

class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

class BGSObjectInstanceExtra {
public:
  static BGSObjectInstanceExtra *MakeCopy(const BSExtraData &arCopy);
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&refCount)); }
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((newRefCount & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned refCount;
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arActorValue) const;
};

class BSTEventSinkPad {
public:
  virtual ~BSTEventSinkPad();
  char pad[0x20];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkPad, public ActorValueOwner {
public:
  char pad60[0x100 - 0x60];
  ExtraDataList *extraList;
};

class Actor : public TESObjectREFR {};

class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pCarryWeight;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

extern float Actor_GetMaxCarryWeight(Actor *self);

template <class T> class NiPointer {
public:
  NiPointer() : pObject(0) {}
  ~NiPointer() {
    if (pObject)
      pObject->DecRefCount();
  }
  void Set(T *value) {
    T *old = pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};

template <int A, int B> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : iHandle(other.iHandle) {}
  unsigned iHandle;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iHandle) {
      unsigned index = aHandle.iHandle & 0x1fffff;
      unsigned age = aHandle.iHandle & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (spSmartPointerOut.pObject->refCount >> 11) != index)
        spSmartPointerOut.Set(0);
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.pObject != 0;
  }
};

template <class I> class BSPointerHandleSmartPointer;
template <class T>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> ahHandle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, *this);
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(T *p) {
    T *old = pObject;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pObject = p;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
  T *pObject;
};

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct ModTreeNode {
  char pad00[0x20];
  const BGSMod::Attachment::Mod **pMods;
  unsigned capacity;
  char pad2c[4];
  unsigned size;
  char pad34[0x48 - 0x34];
  unsigned uiSelected;
};

extern BSPointerHandle<TESObjectREFR> BuildABot_hBuildRobot;
extern BGSObjectInstanceExtra *BuildABot_pOriginalObjectInstanceExtra;
extern const BGSMod::Attachment::Mod *BuildABot_pQueuedPreviewMod;
extern bool BuildABot_QueuedPreviewMod;
extern bool BuildABot_PreviousModSet;
extern BSTSmartPointer<TBO_InstanceData> BuildABot_spOriginalInstanceData;
extern float BuildABot_OriginalHealth;
extern float BuildABot_OriginalCarryWeight;
extern ModTreeNode *BuildABot_pCurrentModNode;
extern const BGSMod::Attachment::Mod *BuildABot_pPreviousMod;

namespace BuildABot {
void QueuePreviewMod(const BGSMod::Attachment::Mod *apNewMod, const BGSMod::Attachment::Mod *apPrevMod);
}

// src: PC_PDB_2019 0x1409ecf00
void BuildABot::QueuePreviewMod(const BGSMod::Attachment::Mod *apNewMod, const BGSMod::Attachment::Mod *apPrevMod) {
  BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(
      BuildABot_hBuildRobot);
  BuildABot_pQueuedPreviewMod = apNewMod;
  BuildABot_QueuedPreviewMod = true;
  if (!BuildABot_pOriginalObjectInstanceExtra) {
    BuildABot_pOriginalObjectInstanceExtra = BGSObjectInstanceExtra::MakeCopy(*sprobot->extraList->GetByType(0x35));
    Actor *pactor = sprobot->cFormType == 0x41 ? static_cast<Actor *>(sprobot.pObject) : 0;
    BuildABot_spOriginalInstanceData = pactor->extraList->GetInstanceData();
    ActorValue &ractorValues = BSTSingletonImplicit<ActorValue>::QInstance();
    BuildABot_OriginalHealth = pactor->GetActorValue(*ractorValues.pCarryWeight);
    BuildABot_OriginalCarryWeight = Actor_GetMaxCarryWeight(pactor);
  }
  if (apNewMod && !BuildABot_PreviousModSet) {
    if (apPrevMod) {
      BuildABot_pPreviousMod = apPrevMod;
    } else {
      ModTreeNode *pnode = BuildABot_pCurrentModNode;
      unsigned uiIndex = pnode->uiSelected;
      BuildABot_pPreviousMod = uiIndex < pnode->size ? pnode->pMods[uiIndex] : 0;
    }
    BuildABot_PreviousModSet = true;
  }
}
}   // namespace ns_BuildABot_QueuePreviewMod

// @f4 0x1409ed760
namespace ns_BuildABot_DoesEquipWeaponHaveOrderHint {
struct AIProcess;
struct EquippedItemArray;

// Private stand-in until Actor lands in include/.
struct ActorBase {
    uint64_t reserved[96];
};
struct Actor : ActorBase {
    AIProcess* pCurrentProcess;
};

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* process);
EquippedItemArray* AIProcess_GetEquippedItemArray(AIProcess* process);

struct HintFinder {
    bool* found;
};
void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(EquippedItemArray* items, HintFinder* functor);

namespace BuildABot {
// src: PC_PDB_2019 0x1409ed760
bool DoesEquipWeaponHaveOrderHint(const Actor& arRobot);
}

bool BuildABot::DoesEquipWeaponHaveOrderHint(const Actor& arRobot)
{
    bool hasEquippedWeapWithHint = false;
    AIProcess* process = arRobot.pCurrentProcess;
    if (process) {
        HintFinder finder = { &hasEquippedWeapWithHint };
        BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
        EquippedItemArray* items = AIProcess_GetEquippedItemArray(process);
        if (items) {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(items, &finder);
        }
    }
    return hasEquippedWeapWithHint;
}
}   // namespace ns_BuildABot_DoesEquipWeaponHaveOrderHint

// @f4 0x1409edb70
namespace ns_lambda_5340594c_operator_call {
class TESForm;
class Actor;
class TBO_InstanceData;
struct InstanceDispatch {
    void* (*destroy)(TBO_InstanceData*, unsigned int flags);
};
class TBO_InstanceData {
public:
    InstanceDispatch* methods;
    volatile long references;
    void release() {
        if (_InterlockedDecrement(&references) == 0)
            methods->destroy(this, 1);
    }
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        if (data) data->release();
    }
    TESForm* form;
    TBO_InstanceData* data;
};
class ActorEquipManager {
public:
    bool EquipObject(Actor*, const BGSObjectInstance&, unsigned int, unsigned int, void*, bool, bool, bool, bool, bool);
};
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;
struct EquipVisitor {
    Actor* actor;
    int lambda_5340594c_operator_call(TESForm* form) const;
};
// src: PC_PDB_2019 0x1409edb70
int EquipVisitor::lambda_5340594c_operator_call(TESForm* form) const {
    BGSObjectInstance object(form, 0);
    BSTSingletonSDMBase_pinstanceS_71->EquipObject(actor, object, 0, 1, 0, false, false, false, true, false);
    return 1;
}
}   // namespace ns_lambda_5340594c_operator_call

// @f4 0x1409efe70
namespace ns_AIProcess_ForEachEquippedItem_lambda_0180d530 {
// AIProcess_ForEachEquippedItem_lambda_0180d530: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_0180d530(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0180d530(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_0180d530
