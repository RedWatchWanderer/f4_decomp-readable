// Functions of bsmain/BSPortalGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTArray_inst.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <type_traits>
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"

// @f4 0x141cbbce0
namespace ns_BSPortalGraphEntry_ctor {
extern long NiRefObject_ms_uiObjects;
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class PortalArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    PortalArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
template<class T> struct NiPointer { T* pObject; NiPointer() : pObject(0) {} };
struct PortalMapTraits {};
struct PortalHashPolicy {};
class PortalMapKernel : public PortalMapTraits, public PortalHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    PortalMapKernel(void* terminator) : pTerminator(terminator) { uiSize=0; uiFree=0; uiLastFree=0; }
};
struct PortalMapAllocator {};
class PortalScatterTable : public PortalMapKernel, public PortalMapAllocator {
public:
    void* pTable;
    PortalScatterTable(void* terminator) : PortalMapKernel(terminator), pTable(0) {}
};
struct PortalHashMapTraits {};
class PortalVisibilityMap : public PortalHashMapTraits, public PortalScatterTable {
public:
    PortalVisibilityMap(void* terminator) : PortalScatterTable(terminator) {}
};
class NiPlane { public: NiPoint3 m_kNormal; float m_fConstant; };
class NiFrustumPlanes { public: NiPlane m_akCullingPlanes[6]; unsigned int m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2]; };
class NiCamera;
namespace BSCoreUtils { class BSCPUFeatures; }
class BSCompoundFrustum {
public:
    struct FunctionOp;
    PortalArray<NiFrustumPlanes> kPlanes;
    PortalArray<FunctionOp> kFunctionOperators;
    NiFrustumPlanes kViewFrustum;
    NiPoint3 kViewPosition;
    const NiCamera* pCamera;
    const BSCoreUtils::BSCPUFeatures* pCPUFeatures;
    int iFreePlane, iFreeOp, iFirstOp;
    bool bSkipViewFrustum, bPrethreaded;
    BSCompoundFrustum();
};
class BSPortalGraph;
class BSMultiBoundRoom;
extern unsigned int BSTScatterTableKernel_deadbeef_BSCompoundFrustum;
class BSPortalGraphEntry : public NiRefObject {
public:
    BSPortalGraph* pPortalGraph;
    PortalArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomAccumList;
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;
    PortalVisibilityMap kVisibilityMap;
    BSCompoundFrustum kCompoundFrustum;
    bool bVisibleUnboundSpace, bEnableAccumulation;
    enum PGE_ROOTVIS { ROOT_NONE=0 } kRootVisibilityType;
    unsigned int uiWorldID;
    BSPortalGraphEntry();
    virtual ~BSPortalGraphEntry();
};
// src: PC_PDB_2019 0x141cbbce0
BSPortalGraphEntry::BSPortalGraphEntry() : kVisibilityMap(&BSTScatterTableKernel_deadbeef_BSCompoundFrustum)
{
    pPortalGraph = 0;
    uiWorldID = 0;
    bVisibleUnboundSpace = true;
    bEnableAccumulation = true;
}
}   // namespace ns_BSPortalGraphEntry_ctor

// @f4 0x141cbc0b0
namespace ns_BSPortalGraphEntry_GetHasSharedVisibleRoom {


class BSPortalGraph; // src: RTTI

// src: RTTI. Only the NiRefObject base is needed for reference counting here.
class BSMultiBoundRoom : public NiRefObject
{
};

// src: Reasoned names for the visible room pointer and array.
typedef NiPointer<BSMultiBoundRoom> VisibleRoomPtr;
typedef BSTArray<VisibleRoomPtr, BSTArrayHeapAllocator> VisibleRoomArray;

// src: Reasoned names for the bounds of the visible room array.
static const VisibleRoomPtr* begin(const VisibleRoomArray& rooms)
{
    return rooms.size == 0 ? nullptr : static_cast<const VisibleRoomPtr*>(rooms.data);
}

static const VisibleRoomPtr* end(const VisibleRoomArray& rooms)
{
    return rooms.size == 0 ? nullptr : static_cast<const VisibleRoomPtr*>(rooms.data) + rooms.size;
}

// src: Reasoned name for the first matching room lookup.
static unsigned int FindVisibleRoomIndex(const VisibleRoomArray& rooms, const BSMultiBoundRoom* room)
{
    const unsigned int roomCount = rooms.size;
    unsigned int foundIndex = UINT32_MAX;
    for (unsigned int index = 0; index < roomCount && foundIndex == UINT32_MAX; ++index)
    {
        const VisibleRoomPtr* entries = static_cast<const VisibleRoomPtr*>(rooms.data);
        if (entries[index] == room)
            foundIndex = index;
    }
    return foundIndex;
}

// src: PC_PDB_2019 0x141cbc0b0
class BSPortalGraphEntry : public NiRefObject
{
public:
    bool GetHasSharedVisibleRoom(BSPortalGraphEntry* apEntry) const;

private:
    enum PGE_ROOTVIS : int;

    BSPortalGraph* pPortalGraph;
    VisibleRoomArray lMultiBoundRoomAccumList;
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;
    // Only the sizes and alignment of these two members are needed here.
    std::aligned_storage<48, 8>::type kVisibilityMap;
    std::aligned_storage<208, 8>::type kCompoundFrustum;
    bool bVisibleUnboundSpace;
    bool bEnableAccumulation;
    PGE_ROOTVIS kRootVisibilityType;
    unsigned int uiWorldID;
};

// src: PC_PDB_2019 0x141cbc0b0
bool BSPortalGraphEntry::GetHasSharedVisibleRoom(BSPortalGraphEntry* apEntry) const
{
    bool result = false;
    if (bVisibleUnboundSpace && apEntry->bVisibleUnboundSpace)
    {
        result = true;
    }
    else if (lMultiBoundRoomAccumList.size > 0 && apEntry->lMultiBoundRoomAccumList.size > 0)
    {
        for (VisibleRoomPtr room : lMultiBoundRoomAccumList)
        {
            bool hasSharedRoom = FindVisibleRoomIndex(apEntry->lMultiBoundRoomAccumList, room) != UINT32_MAX;
            result = hasSharedRoom;
            if (hasSharedRoom)
                break;
        }
    }
    return result;
}
}   // namespace ns_BSPortalGraphEntry_GetHasSharedVisibleRoom

// @f4 0x141cbc450
namespace ns_BSPortalGraph_ctor {
extern long NiRefObject_ms_uiObjects;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

class NiRefObject
{
public:
    NiRefObject()
    {
        m_uiRefCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class NiAVObject : public NiObject
{
};

class NiNode : public NiAVObject
{
};

class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
class NiTPointerList
{
public:
    NiTPointerList()
    {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }

    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
};

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    void SetAllocSize(uint32_t uiCapacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, uiCapacity, sizeof(T));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPortalGraph : public NiRefObject
{
public:
    BSPortalGraph();

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode> > kUnboundNodes;
    unsigned int uiWorldID;
};

// src: PC_PDB_2019 0x141cbc450
BSPortalGraph::BSPortalGraph()
{
    spPortalNodeRoot = 0;
    uiWorldID = 0;
    kAttachAlwaysRenderQueue.SetAllocSize(100);
    kDetachAlwaysRenderQueue.SetAllocSize(500);
}
}   // namespace ns_BSPortalGraph_ctor

// @f4 0x141cbcf00
namespace ns_BSPortalGraph_ProcessQueue {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray<T>::iterator: a pointer to the element)
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Destroys every element and keeps the block.
    void Clear()
    {
        if (data)
        {
            const uint32_t uiSize = size;
            T* pItem = static_cast<T*>(data);
            for (uint32_t i = 0; i < uiSize; ++i, ++pItem)
                pItem->~T();
            size = 0;
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long auiMilliseconds);

// Locking a non-reentrant spin lock: spin with Sleep(0) for a while, then back off with Sleep(1).
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>
{
    static void Lock(BSNonReentrantSpinLock& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

class NiAVObject : public NiRefObject
{
};

// src: PC_PDB_2019 (BSPortalGraph: the always-render children queued for attaching at 0x78 and for detaching at 0x90)
class BSPortalGraph
{
public:
    void ProcessQueue();

private:
    void AttachSafeQAlwaysRenderChild(NiAVObject* apChild);
    void DetachSafeQAlwaysRenderChild(NiAVObject* apChild);

    char cData00[0x78];
    BSTArray<NiPointer<NiAVObject> > kQueuedAttaches;   // 0x78
    BSTArray<NiPointer<NiAVObject> > kQueuedDetaches;   // 0x90
};

extern BSNonReentrantSpinLock kAlwaysQueueCrit;   // the portal graph queue lock

// Attaches and detaches the queued always-render children, then empties both queues.
// src: PC_PDB_2019 0x141cbcf00
void BSPortalGraph::ProcessQueue()
{
    BSAutoLock<BSNonReentrantSpinLock> kLock(kAlwaysQueueCrit);
    {
        BSTArray<NiPointer<NiAVObject> >::iterator it = kQueuedAttaches.begin();
        BSTArray<NiPointer<NiAVObject> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<NiAVObject> >::iterator itEnd = kQueuedAttaches.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                AttachSafeQAlwaysRenderChild((*rit).m_pObject);
        }
    }
    kQueuedAttaches.Clear();
    {
        BSTArray<NiPointer<NiAVObject> >::iterator it = kQueuedDetaches.begin();
        BSTArray<NiPointer<NiAVObject> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<NiPointer<NiAVObject> >::iterator itEnd = kQueuedDetaches.end(); rit != itEnd; ++rit)
        {
            if ((*rit).m_pObject)
                DetachSafeQAlwaysRenderChild((*rit).m_pObject);
        }
    }
    kQueuedDetaches.Clear();
}
}   // namespace ns_BSPortalGraph_ProcessQueue

// @f4 0x141cbd340
namespace ns_BSPortalGraph_DetachSafeQAlwaysRenderChild {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void DecRefCount() throw() {
    unsigned int uiNewCount = _InterlockedDecrement(&refCount);
    if (uiNewCount == 0)
      DeleteThis();
  }
};
class NiObject : public NiRefObject {
public:
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
  virtual void Unk10();
  virtual void Unk11();
  virtual void Unk12();
  virtual void Unk13();
  virtual void Unk14();
  virtual void Unk15();
  virtual void Unk16();
  virtual void Unk17();
  virtual void Unk18();
  virtual void Unk19();
  virtual void Unk1A();
  virtual void Unk1B();
  virtual void Unk1C();
  virtual void Unk1D();
  virtual void Unk1E();
  virtual void Unk1F();
  virtual void Unk20();
  virtual void Unk21();
  virtual void Unk22();
  virtual void Unk23();
  virtual void Unk24();
  virtual void Unk25();
  virtual void Unk26();
  virtual void Unk27();
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
};
class NiAVObject : public NiObject {
public:
  virtual void SetAppCulled(bool abAppCulled);
};
class NiNode;
class BSOcclusionShape;
class BSPortal;
class BSMultiBoundRoom;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <class T> struct NiTPointerList {
  void *vtable;
  void *head;
  void *tail;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) throw() { return static_cast<T *>(data)[i]; }
  __forceinline void RemoveFast(unsigned index) throw() {
    unsigned count = (size - index - 1 < 1) ? size - index - 1 : 1;
    static_cast<T *>(data)[index].~T();
    MoveItems(data, index, size - count, count, sizeof(T));
    --size;
  }
  template <class U> unsigned Find(const U &item) const throw() {
    unsigned index = -1;
    for (unsigned i = 0; i < size && index == -1; ++i)
      if (static_cast<T *>(data)[i] == item)
        index = i;
    return index;
  }
};

class BSPortalGraph : public NiRefObject {
public:
  NiTPointerList<BSOcclusionShape *> lOccluderList;
  NiTPointerList<BSPortal *> lPortalList;
  BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
  BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
  NiPointer<NiNode> spPortalNodeRoot;
  BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
  BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
  BSTArray<NiPointer<NiNode> > kUnboundNodes;
  unsigned uiWorldID;

private:
  void DetachSafeQAlwaysRenderChild(NiAVObject *pkChild);
};

// src: PC_PDB_2019 0x141cbd340
void BSPortalGraph::DetachSafeQAlwaysRenderChild(NiAVObject *pkChild) {
  for (unsigned i = 0; i < m_kAlwaysRenderChildren.size; ++i) {
    NiPointer<NiAVObject> spChild = m_kAlwaysRenderChildren[i];
    if (spChild && spChild == pkChild) {
      m_kAlwaysRenderChildren.RemoveFast(i);
      spChild->SetAppCulled(false);
      return;
    }
  }
  if (pkChild) {
    unsigned index = kAttachAlwaysRenderQueue.Find(pkChild);
    if (index != -1) {
      pkChild->SetAppCulled(false);
      kAttachAlwaysRenderQueue.RemoveFast(index);
    }
  }
}
}   // namespace ns_BSPortalGraph_DetachSafeQAlwaysRenderChild
