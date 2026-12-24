// Functions of shared/misc/BGSInventoryList in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"

// @f4 0x1401ab350
namespace ns_BGSInventoryList_BuildFromContainer {
void BSReadWriteLock_LockForWrite(void* lock);
void BSReadWriteLock_UnlockWrite(void* lock);
void TESContainer_ForEachContainerObject_lambda_3e19872c(void* target, void** owner);

struct Holder_1401ab350 {
    char unk00[0x78];
    void* lock;
};

struct ScopedWriteLock_1401ab350 {
    void* lock;

    explicit ScopedWriteLock_1401ab350(void* target) : lock(target)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedWriteLock_1401ab350()
    {
        if (lock != 0)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

void BGSInventoryList_BuildFromContainer(Holder_1401ab350* holder, void* target)
{
    ScopedWriteLock_1401ab350 guard(&holder->lock);
    void* owner = holder;
    TESContainer_ForEachContainerObject_lambda_3e19872c(target, &owner);
}
}   // namespace ns_BGSInventoryList_BuildFromContainer

// @f4 0x1401aba60
namespace ns_BGSInventoryList_Clear {
// src: PC_PDB_2019 0x1401aba60
// void BGSInventoryList::Clear() (Shared/misc/BGSInventoryList.cpp): under the write lock, destroys every item stack,
// frees the array, drops the owner's inventory agents and tells the listeners the list was cleared.

// src: PC_PDB_2019 (BSReadWriteLock, reduced to what this function uses)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>)
class TESObjectREFR;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, one stack list of a base object)
class BGSInventoryItem
{
public:
    ~BGSInventoryItem();

    TESBoundObject* pObject;   // 00
    void* pStackData;          // 08
};

// src: PC_PDB_2019 (BGSInventoryListEvent::Event)
namespace BGSInventoryListEvent
{
enum Type
{
    kAddStack = 0,
    kChangedStack = 1,
    kAddNewItem = 2,
    kRemoveItem = 3,
    kClear = 4,
    kUpdateWeight = 5
};

struct Event
{
    Event(Type aeChangeType, BSPointerHandle<TESObjectREFR> ahOwner, TESBoundObject* apObjAffected,
          uint32_t auiCount, uint32_t auiStackID)
        : usChangeType((uint16_t)aeChangeType), hOwner(ahOwner), pObjAffected(apObjAffected), uiCount(auiCount),
          uiStackID(auiStackID)
    {
    }

    uint16_t usChangeType;                   // 00
    BSPointerHandle<TESObjectREFR> hOwner;   // 04
    TESBoundObject* pObjAffected;            // 08
    uint32_t uiCount;                        // 10
    uint32_t uiStackID;                      // 14
};
}

// src: PC_PDB_2019 (BSTEventSource<BGSInventoryListEvent::Event>, reduced)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);

    char Sinks[0x58];   // 00
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    void RemoveAllAgents(BSPointerHandle<TESObjectREFR> ahOwner);
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface singleton

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    void Clear();

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 58
    float fCachedWeight;                                        // 70
    BSPointerHandle<TESObjectREFR> hOwner;                      // 74
    BSReadWriteLock RWLock;                                     // 78
};

void BGSInventoryList::Clear()
{
    if (DataA.size) {
        BSAutoWriteLock locker(&RWLock);
        DataA.Clear();
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RemoveAllAgents(hOwner);
        Notify(BGSInventoryListEvent::Event(BGSInventoryListEvent::kClear, hOwner, 0, 0, 0));
    }
}
}   // namespace ns_BGSInventoryList_Clear

// @f4 0x1401abbb0
namespace ns_BGSInventoryList_GetQuestItemCount {
class TESObjectREFR;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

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

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

class TESForm
{
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        ExtraDataList* pExtra;        // +0x18
        int32_t iCount;               // +0x20
    };

    template <class F>
    int ForEachStack(F& arFunctor) const
    {
        int eResult = 1;
        for (Stack* pStack = pStackData; eResult == 1 && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct CountQuestItemsFunctor
{
    CountQuestItemsFunctor(unsigned int& aruiCount) : ruiCount(aruiCount) {}
    int operator()(const BGSInventoryItem::Stack& arStack)
    {
        if (arStack.pExtra->HasQuestObjectAlias())
            ruiCount += arStack.iCount;
        return 1;
    }
    unsigned int& ruiCount;
};

class BGSInventoryList
{
public:
    unsigned int GetQuestItemCount(const TESBoundObject* apObject) const;
    unsigned int FindItemIndex(const TESBoundObject* apObject) const;

    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> DataA;   // +0x58
    float fCachedWeight;                // +0x70
    uint32_t hOwner;                    // +0x74
    mutable BSReadWriteLock RWLock;     // +0x78
};

// src: PC_PDB_2019 0x1401abbb0
unsigned int BGSInventoryList::GetQuestItemCount(const TESBoundObject* apObject) const
{
    BSAutoReadLock lock(&RWLock);
    unsigned int uiCount = 0;
    unsigned int uiIndex = FindItemIndex(apObject);
    if (uiIndex < DataA.size)
    {
        CountQuestItemsFunctor functor(uiCount);
        DataA[uiIndex].ForEachStack(functor);
    }
    return uiCount;
}
}   // namespace ns_BGSInventoryList_GetQuestItemCount

// @f4 0x1401abcc0
namespace ns_BGSInventoryList_EquipItem {
class HandleManager;
class TESBoundObject;
class ExtraDataList;
class BGSEquipSlot;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

// src: PC_PDB_2019 (BGSEquipIndex; 4 bytes)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;           // 00
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x1403fe4f0
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSInventoryItem; 0x10 bytes: the base object, then the first stack)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 0x1401a6fd0
    void SetEquipState(bool abEquipped, const ExtraDataList* apExtra, const BGSEquipSlot* apSlot,
                       unsigned int auiNumber, bool abForceEquip, bool abLocked);

    TESBoundObject* pObject;    // 00
    void* spStackData;          // 08
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    T* operator->() const { return pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }
};

// src: PC_PDB_2019 (BSTEventSource<BGSInventoryListEvent::Event>; 0x58 bytes)
// src: modding-community layout (the sinks, the sinks waiting to be added and removed, the lock, the notifying flag)
class BSTEventSource_BGSInventoryListEvent
{
public:
    BSTArray<void*, BSTArrayHeapAllocator> Sinks;                  // 00
    BSTArray<void*, BSTArrayHeapAllocator> PendingRegisters;       // 18
    BSTArray<void*, BSTArrayHeapAllocator> PendingUnregisters;     // 30
    BSSpinLock SinkLock;                                            // 48
    bool bNotifying;                                                // 50
};

// src: PC_PDB_2019 (BGSInventoryList; 0x80 bytes)
class BGSInventoryList : public BSTEventSource_BGSInventoryListEvent
{
public:
    void EquipItem(TESBoundObject* apObject, unsigned int auiNumber, const ExtraDataList* apExtra,
                   BGSEquipIndex aEquipIndex, bool abForceEquip);

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;    // 58
    float fCachedWeight;                                        // 70
    BSPointerHandle<TESObjectREFR> hOwner;                      // 74
    BSReadWriteLock RWLock;                                     // 78
};

// src: PC_PDB_2019 0x1401abcc0
// Finds the item of the given object and equips it on the reference that owns the list.
void BGSInventoryList::EquipItem(TESBoundObject* apObject, unsigned int auiNumber, const ExtraDataList* apExtra,
                                 BGSEquipIndex aEquipIndex, bool abForceEquip)
{
    // Hold the list's read lock while the items are searched.
    // Q14: the lock is taken and released by hand, with the release written out on both ways out; a scoped lock
    // guard swaps the registers of the lock and of the object, and a single release at the end swaps the lock and
    // the list.
    BSReadWriteLock* pLock = &RWLock;
    pLock->LockForRead();
    for (BSTArrayIterator<BGSInventoryItem> it = DataA.ElementsBegin(), itEnd = DataA.ElementsEnd(); it != itEnd; ++it)
    {
        // Q14: the item is reached through a const reference to the iterator; using the iterator directly keeps it
        // in a register only, where the game also stores it on the stack after every step.
        const BSTArrayIterator<BGSInventoryItem>& itCurrent = it;
        if (itCurrent->pObject == apObject)
        {
            {
                // Look the owner up by its handle and equip the item on it in the slot asked for.
                BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(hOwner));
                if (spref)
                    itCurrent->SetEquipState(true, apExtra, spref->GetEquipSlot(aEquipIndex), auiNumber, abForceEquip,
                                             false);
            }
            if (pLock)
                pLock->UnlockRead();
            return;
        }
    }
    if (pLock)
        pLock->UnlockRead();
}
}   // namespace ns_BGSInventoryList_EquipItem

// @f4 0x1401abe70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryList_ProcessShouldEquipItems {
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class ExtraDataList;
class TESObjectREFR;
class ScrapHeap;
class BSTSmartPointerIntrusiveRefCount;

template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

struct BSIntrusiveRefCounted {
    unsigned uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        bool ShouldEquip() const { return (usFlags & 0x10) != 0; } // inferred name
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned uiCount;
        unsigned short usFlags;
    };
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap; // inferred name
    void* data;
    unsigned capacity;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};
template<class T, class U> struct BSTTuple {
    BSTTuple(T a, U b) : first(a), second(b) {}
    T first;
    U second;
};

namespace BGSInventoryListEvent { class Event; }
template<class T> class BSTEventSink;
template<class T> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
    unsigned uiHandle; // inferred name
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
private:
    unsigned owningThread;
    volatile unsigned lockCount;
};
template<class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR> hOwner;
    BSReadWriteLock RWLock;
public:
    void ProcessShouldEquipItems(BSScrapArray<BSTTuple<unsigned, unsigned> >& arItemsToReEquipOUT);
};

// src: PC_PDB_2019 0x1401abe70
void BGSInventoryList::ProcessShouldEquipItems(BSScrapArray<BSTTuple<unsigned, unsigned> >& arItemsToReEquipOUT)
{
    typedef BSTTuple<unsigned, unsigned> IndexPair;
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
    for (unsigned itemIndex = 0; itemIndex < DataA.size; ++itemIndex) {
        unsigned stackIndex = 0;
        for (BGSInventoryItem::Stack* stack = DataA[itemIndex].spStackData.pPtr;
             stack; stack = stack->spNextStack.pPtr, ++stackIndex) {
            if (stack->ShouldEquip()) {
                unsigned flags = stack->usFlags & ~0x10u;
                stack->usFlags = static_cast<unsigned short>(flags);
                if (!(flags & 7)) {
                    unsigned index = arItemsToReEquipOUT.AddUninitialized(
                        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arItemsToReEquipOUT),
                        arItemsToReEquipOUT.capacity, sizeof(IndexPair));
                    if (index != unsigned(-1)) {
                        new (static_cast<IndexPair*>(arItemsToReEquipOUT.data) + index) IndexPair(itemIndex, stackIndex);
                    }
                }
            }
        }
    }
}
}   // namespace ns_BGSInventoryList_ProcessShouldEquipItems
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401ac0a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryList_RemoveItemsConditionally {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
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

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Adds one element's room at the end; returns its index (-1 when the array could not grow).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
    }
};

// src: PC_PDB_2019 (BSScrapArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes: the object and its first stack)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack: the next stack at 0x10)
    class Stack
    {
    public:
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;   // 0x10
    };

    bool RemoveStack(Stack* apStack);

    TESBoundObject* pObject;
    Stack* pStackData;   // 0x08
};

// src: PC_PDB_2019 (BGSInventoryList, 128 bytes: its event source, then the items at 0x58, the owner at 0x74, the lock at 0x78)
class BGSInventoryList
{
public:
    void RemoveItemsConditionally(bool (*aConditionFn)(const BGSInventoryItem::Stack&));

protected:
    void RemoveItem(uint32_t auiIndex);

public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;   // 0x58
    float fCachedWeight;                // 0x70
    unsigned int hOwner;                // 0x74, the owner reference's handle
    BSReadWriteLock RWLock;             // 0x78
};

// Removes the stacks the function picks; an item whose stacks are all picked is removed whole.
// src: PC_PDB_2019 0x1401ac0a0
void BGSInventoryList::RemoveItemsConditionally(bool (*aConditionFn)(const BGSInventoryItem::Stack&))
{
    BSAutoWriteLock kLock(&RWLock);
    if (aConditionFn)
    {
        for (uint32_t i = 0; i < DataA.QSize(); ++i)
        {
            BSScrapArray<BGSInventoryItem::Stack*> StacksToRemoveA;
            bool bRemoveAll = true;
            for (BGSInventoryItem::Stack* pStack = DataA[i].pStackData; pStack; pStack = pStack->pNextStack)
            {
                if (aConditionFn(*pStack))
                {
                    const uint32_t uiIndex = StacksToRemoveA.AddUninitialized();
                    if (uiIndex != 0xffffffff)
                        new (static_cast<BGSInventoryItem::Stack**>(StacksToRemoveA.data) + uiIndex) BGSInventoryItem::Stack*(pStack);
                }
                else
                    bRemoveAll = false;
            }
            if (bRemoveAll)
            {
                RemoveItem(i);
                --i;
            }
            else
            {
                for (uint32_t j = 0; j < StacksToRemoveA.QSize(); ++j)
                    DataA[i].RemoveStack(StacksToRemoveA[j]);
            }
        }
    }
}
}   // namespace ns_BGSInventoryList_RemoveItemsConditionally
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401ac3e0
namespace ns_BGSInventoryList_ModTorchTimer {
class TESObjectREFR;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile int32_t iLock;
};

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

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

extern "C" BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class TESForm
{
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator {
        iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSInventoryItem
{
public:
    class Stack;

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
        virtual bool UseDefaultStackIfNoMatch() const;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class HasExtraDataFunctor : public StackDataCompareFunctor
    {
    public:
        HasExtraDataFunctor(uint8_t aeType) : eType(aeType) {}
        virtual bool CompareData(const Stack& arStack);

        uint8_t eType;
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abSkipEquipped, BSPointerHandle<TESObjectREFR> ahContainer);

    TESBoundObject* pObject;
    Stack* pStackData;
};

class ModTimeLeftFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    ModTimeLeftFunctor(float afDelta) : fTimeLeft(0.0f), fDelta(afDelta) {}
    virtual void WriteDataImpl(TESBoundObject& arObject, BGSInventoryItem::Stack& arStack);

    float fTimeLeft;   // +0x10
    float fUnused;     // +0x14
    float fDelta;      // +0x18
};

class BGSInventoryList
{
public:
    float ModTorchTimer(float afDelta);

    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> DataA;   // +0x58
    float fCachedWeight;                // +0x70
    uint32_t hOwner;                    // +0x74
    BSReadWriteLock RWLock;             // +0x78
};

// src: PC_PDB_2019 0x1401ac3e0
float BGSInventoryList::ModTorchTimer(float afDelta)
{
    float fTimeLeft = -1.0f;
    BSAutoReadLock lock(&RWLock);
    for (BSTArray<BGSInventoryItem>::iterator it = DataA.begin(), itEnd = DataA.end(); it != itEnd; ++it)
    {
        BGSInventoryItem& rItem = *it;
        if (rItem.pObject && rItem.pObject->formType == 0x22 && HasIndexedStackActivity(&rItem, 0))
        {
            BGSInventoryItem::HasExtraDataFunctor compare(0x27);
            ModTimeLeftFunctor write(afDelta);
            rItem.FindAndWriteStackData(compare, write, false, BSUntypedPointerHandle_21_5_hNull);
            fTimeLeft = write.fTimeLeft;
            break;
        }
    }
    return fTimeLeft;
}
}   // namespace ns_BGSInventoryList_ModTorchTimer

// @f4 0x1401ac510
namespace ns_BGSInventoryList_ProcessWeaponStrikeMagic {
// src: PC_PDB_2019 0x1401ac510

class TESBoundObject;
class EnchantmentItem;
class AlchemyItem;
class TESObjectREFR;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

template <uint32_t T1 = 21, uint32_t T2 = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : hHandle(arOther.hHandle) {}
    Handle hHandle;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiThreadID;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    class Stack;

    class StackDataCompareFunctor {
    public:
        virtual bool CompareStack(const Stack& arStack) = 0;
        virtual bool UseDefaultStack();
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor(bool abFlag1 = true, bool abFlag2 = false)
            : bWriteNeeded(abFlag1), bFlag2(abFlag2) {}
        virtual void WriteStack(TESBoundObject& arBaseObj, Stack& arStack) = 0;
        virtual void WriteExtra();
        bool bWriteNeeded;
        bool bFlag2;
    };

    bool FindAndWriteStackData(
        StackDataCompareFunctor& arCompare,
        StackDataWriteFunctor& arWrite,
        bool abDoNotify,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwner);

    TESBoundObject* pObject;
    void* spStackData;
};

class ProcessWeaponStrikeMagicFunctor :
    public BGSInventoryItem::StackDataCompareFunctor,
    public BGSInventoryItem::StackDataWriteFunctor {
public:
    ProcessWeaponStrikeMagicFunctor()
        : pEnchantment(nullptr), pPoison(nullptr) {}

    virtual bool CompareStack(const BGSInventoryItem::Stack&);
    virtual void WriteStack(TESBoundObject&, BGSInventoryItem::Stack&);

    EnchantmentItem* pEnchantment;
    AlchemyItem* pPoison;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* ptr = 0) : p(ptr) {}
        T* operator->() const { return p; }
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& other) const { return p != other.p; }
    };
    iterator begin() { if (!size) return iterator(0); return iterator(static_cast<T*>(this->data)); }
    iterator end() { if (!size) return iterator(0); return iterator(static_cast<T*>(this->data) + size); }
};

namespace BGSInventoryListEvent { struct Event; }
template <class T> class BSTEventSink;

template <class T>
class BSTEventSource {
public:
    BSTArray<BSTEventSink<T>*> kSinks;
    BSTArray<BSTEventSink<T>*> kPendingRegisters;
    BSTArray<BSTEventSink<T>*> kPendingUnregisters;
    BSSpinLock kLock;
    bool bNotifying;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void ProcessWeaponStrikeMagic(
        TESBoundObject* apWeapon,
        EnchantmentItem*& apEnchantmentOUT,
        AlchemyItem*& apPoisonOUT);

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;
    BSReadWriteLock RWLock;
};

void BGSInventoryList::ProcessWeaponStrikeMagic(
    TESBoundObject* apWeapon,
    EnchantmentItem*& apEnchantmentOUT,
    AlchemyItem*& apPoisonOUT)
{
    apEnchantmentOUT = nullptr;
    apPoisonOUT = nullptr;

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);

    for (BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::iterator pIter = DataA.begin(), pEnd = DataA.end(); pIter != pEnd; ++pIter) {
        if (pIter->pObject == apWeapon) {
            ProcessWeaponStrikeMagicFunctor functor;
            pIter->FindAndWriteStackData(
                functor,
                functor,
                false,
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >());
            apEnchantmentOUT = functor.pEnchantment;
            apPoisonOUT = functor.pPoison;
            break;
        }
    }
}
}   // namespace ns_BGSInventoryList_ProcessWeaponStrikeMagic

// @f4 0x1401ac610
namespace ns_BGSInventoryList_GetDisplayFullName {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem::GetDisplayFullName)
class BGSInventoryItem
{
public:
    const char* GetDisplayFullName(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    void* spStack;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BGSInventoryList::GetDisplayFullName)
class BGSInventoryList
{
public:
    const char* GetDisplayFullName(TESBoundObject* apObj, unsigned int auiStackID) const;

    char cListData[0x58];
    BSTArray<BGSInventoryItem> DataA;    // 0x58
    float fCachedWeight;                 // 0x70
    unsigned int hOwner;                 // 0x74: BSPointerHandle<TESObjectREFR>
    mutable BSReadWriteLock RWLock;      // 0x78
};

// Stops at the first item of the object that gives a display name.
struct FindDisplayNameFunctor
{
    TESBoundObject* pObject;
    unsigned int uiStackID;
    const char*& rpName;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject == pObject)
        {
            rpName = arItem.GetDisplayFullName(uiStackID);
            if (rpName)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// Finds the display name of the first stack of an object in the list.
// src: PC_PDB_2019 0x1401ac610
const char* BGSInventoryList::GetDisplayFullName(TESBoundObject* apObj, unsigned int auiStackID) const
{
    const char* pName = 0;
    BSAutoReadLock kLock(RWLock);
    FindDisplayNameFunctor kFunctor = { apObj, auiStackID, pName };
    DataA.ForEach(kFunctor);
    return pName;
}
}   // namespace ns_BGSInventoryList_GetDisplayFullName

// @f4 0x1401ac6c0
namespace ns_BGSInventoryList_PoisonObject {
struct Object {
    void* key;
    void* value;
};

struct Table {
    uint8_t unk00[0x58];
    Object* entries;
    uint8_t unk60[8];
    uint32_t count;
    uint8_t unk6c[0xc];
    uint64_t lock;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BGSInventoryItem_Poison(void* entry, void* arg, uint32_t flags);

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void BGSInventoryList_PoisonObject(Table* table, void* key, void* arg, uint32_t flags)
{
    ReadGuard guard(&table->lock);

    Object* end = 0;
    Object* begin = 0;
    uint32_t count = table->count;
    if (count != 0) {
        begin = table->entries;
        end = begin + count;
    }

    for (Object* entry = begin; entry != end; ++entry) {
        if (entry->key == key) {
            BGSInventoryItem_Poison(entry, arg, flags);
            break;
        }
    }
}
}   // namespace ns_BGSInventoryList_PoisonObject

// @f4 0x1401ac7f0
namespace ns_BGSInventoryList_FindAndWriteStackDataForItem_TESBoundObject {
// src: PC_PDB_2019 0x1401ac7f0

class TESBoundObject;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriter;
    long iCount;
};

// Holds a read lock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

class BGSInventoryItem {
public:
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;
};

extern uint32_t hPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

typedef bool (*ObjectCompare)(TESBoundObject*, TESBoundObject*);

// The visitor's captures (all by reference).
struct FindAndWrite {
    ObjectCompare* ppfnCompare;
    TESBoundObject** ppObject;
    BGSInventoryItem::StackDataCompareFunctor* pCompare;
    BGSInventoryItem::StackDataWriteFunctor* pWrite;
    uint32_t* phEventSource;
    bool* pbAlwaysContinue;
};

struct ItemArray;

void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e0581ae2(ItemArray* apItems, FindAndWrite& arFunctor);

class BGSInventoryList {
public:
    void FindAndWriteStackDataForItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
                                      BGSInventoryItem::StackDataWriteFunctor& arWriteFunc,
                                      bool (*apfnCompare)(TESBoundObject*, TESBoundObject*), bool abAlwaysContinue);

    uint8_t unk00[0x58];
    uint8_t Items[0x18];
    uint8_t unk70[0x74 - 0x70];
    uint32_t hOwner;
    BSReadWriteLock Lock;
};

// Finds the stack data of the item under the read lock and writes it; events come from the player's inventory only.
void BGSInventoryList::FindAndWriteStackDataForItem(TESBoundObject* apObject,
                                                    BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
                                                    BGSInventoryItem::StackDataWriteFunctor& arWriteFunc,
                                                    bool (*apfnCompare)(TESBoundObject*, TESBoundObject*),
                                                    bool abAlwaysContinue)
{
    uint32_t heventSource = hOwner == hPlayer_2 ? hPlayer_2 : BSUntypedPointerHandle_21_5_hNull;
    FindAndWrite kFunctor = { &apfnCompare, &apObject, &arCompareFunc, &arWriteFunc, &heventSource,
                                       &abAlwaysContinue };
    BSAutoReadLock kLock(&Lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e0581ae2(reinterpret_cast<ItemArray*>(Items), kFunctor);
}
}   // namespace ns_BGSInventoryList_FindAndWriteStackDataForItem_TESBoundObject

// @f4 0x1401acaa0
namespace ns_BGSInventoryList_SetItemOriginalReference {
class TESForm;
class BGSInventoryItem;

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class TESObjectREFR;

struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

struct BSAutoWriteLock {
    BSAutoWriteLock(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

class InventoryFunctor {
public:
    InventoryFunctor() : active(true), stop(false) {}
    virtual bool operator()(BGSInventoryItem& item);

    bool active;
    bool stop;
};

class SetItemOriginalReferenceFunctor : public InventoryFunctor {
public:
    SetItemOriginalReferenceFunctor(BSPointerHandle<TESObjectREFR> ref) : originalRef(ref) {}
    virtual bool operator()(BGSInventoryItem& item);

    BSPointerHandle<TESObjectREFR> originalRef;
};

struct SetItemOriginalReferenceVisit {
    TESForm** specificForm;
    bool* overwrite;
    SetItemOriginalReferenceFunctor* functor;
};

struct InventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e03788c3(SetItemOriginalReferenceVisit& visit);
};

class BGSInventoryList {
public:
    void SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahOriginalRef, bool abOverwrite, TESForm* apSpecificForm);

    uint8_t unk00[0x58];
    InventoryItemArray DataA;               // 0x58
    float fCachedWeight;                    // 0x70
    uint32_t hOwner;                        // 0x74
    BSReadWriteLock RWLock;                 // 0x78
};

// src: PC_PDB_2019 0x1401acaa0
void BGSInventoryList::SetItemOriginalReference(BSPointerHandle<TESObjectREFR> ahOriginalRef, bool abOverwrite, TESForm* apSpecificForm)
{
    SetItemOriginalReferenceFunctor functor(ahOriginalRef);
    SetItemOriginalReferenceVisit visit = { &apSpecificForm, &abOverwrite, &functor };
    BSAutoWriteLock writeControl(&RWLock);
    DataA.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e03788c3(visit);
}
}   // namespace ns_BGSInventoryList_SetItemOriginalReference

// @f4 0x1401ad330
namespace ns_BGSInventoryList_InitLoadGame {
class TESForm;
class TESObjectREFR;
class BGSLoadFormBuffer;

namespace BGSInventoryListEvent {
    struct Event;
}

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock); // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock); // BSReadWriteLock::UnlockRead

template <class T>
struct InventoryReadLockPolicy {
    static void Lock(T& arLock) { BSReadWriteLock_LockForRead(&arLock); }
    static void Unlock(T& arLock) { BSReadWriteLock_UnlockRead(&arLock); }
};

class BGSChangeFlags {
public:
    uint32_t uiFlags; // 0x00
};

class BGSLoadGameBuffer {
public:
    void* pVftable;      // 0x00
    void* pBuffer;       // 0x08
    uint64_t unk10;      // 0x10
    uint32_t uiSize;     // 0x18
    uint32_t unk1C;      // 0x1C
    uint32_t unk20;      // 0x20
    uint32_t uiPosition; // 0x24
};

class BGSLoadFormData {
public:
    TESForm* GetForm(); // 0x140d06430

    uint32_t uiFormID;             // 0x00
    uint32_t uiSize;               // 0x04
    uint32_t uiUncompressedSize;   // 0x08
    uint32_t pad0C;                // 0x0C
    TESForm* pForm;                // 0x10
    BGSChangeFlags ChangeFlags;    // 0x18
    BGSChangeFlags OldChangeFlags; // 0x1C
    uint16_t usFlags;              // 0x20
    uint8_t cVersion;              // 0x22
    uint8_t pad23[5];              // 0x23
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

class BGSInventoryItem {
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer); // 0x1401a6990

    void* pObject; // 0x00
    void* pStack;  // 0x08
};

template <class T>
class InventoryArrayIterator {
public:
    InventoryArrayIterator(T* apItem = 0) : pItem(apItem) {}
    InventoryArrayIterator(const InventoryArrayIterator& arOther) : pItem(arOther.pItem) {}
    ~InventoryArrayIterator() {}

    bool operator!=(const InventoryArrayIterator& arOther) const { return pItem != arOther.pItem; }
    InventoryArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    InventoryArrayIterator<BGSInventoryItem> BeginItems() {
        return InventoryArrayIterator<BGSInventoryItem>(
            DataA.size == 0 ? 0 : static_cast<BGSInventoryItem*>(DataA.data));
    }

    InventoryArrayIterator<BGSInventoryItem> EndItems() {
        return InventoryArrayIterator<BGSInventoryItem>(
            DataA.size == 0 ? 0 : static_cast<BGSInventoryItem*>(DataA.data) + DataA.size);
    }

    template <class Functor>
    void ForEach(const Functor& arFunctor) {
        BSAutoLock<BSReadWriteLock, InventoryReadLockPolicy> lock(RWLock);
        for (InventoryArrayIterator<BGSInventoryItem> it = BeginItems(), end = EndItems(); it != end; ++it) {
            if (arFunctor(*it) == BSContainer::kAbort) {
                break;
            }
        }
    }

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;                 // 0x58
    float fCachedWeight;                                                     // 0x70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;   // 0x74
    BSReadWriteLock RWLock;                                                  // 0x78
};

// src: PC_PDB_2019 0x1401ad330
void BGSInventoryList::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
    TESForm* pForm = apLoadGameBuffer->GetForm();
    BGSChangeFlags savedChangeFlags = apLoadGameBuffer->ChangeFlags;
    BGSChangeFlags savedOldFlags = apLoadGameBuffer->OldChangeFlags;
    uint32_t uiFormID = apLoadGameBuffer->uiFormID;

    apLoadGameBuffer->pForm = 0;
    apLoadGameBuffer->uiFormID = 0;
    apLoadGameBuffer->ChangeFlags.uiFlags = 0x400;
    apLoadGameBuffer->OldChangeFlags.uiFlags = 0;

    ForEach([&](BGSInventoryItem& arItem) {
        arItem.InitLoadGame(apLoadGameBuffer);
        return BSContainer::kContinue;
    });

    apLoadGameBuffer->pForm = pForm;
    apLoadGameBuffer->uiFormID = uiFormID;
    apLoadGameBuffer->ChangeFlags = savedChangeFlags;
    apLoadGameBuffer->OldChangeFlags = savedOldFlags;
}
}   // namespace ns_BGSInventoryList_InitLoadGame

// @f4 0x1401ad400
namespace ns_BGSInventoryList_FinishLoadGame {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class BGSLoadFormBuffer;

class BGSInventoryItem
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apBuffer);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apBuffer);

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x1401ad400
void BGSInventoryList::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.FinishLoadGame(apLoadGameBuffer);
}
}   // namespace ns_BGSInventoryList_FinishLoadGame

// @f4 0x1401ad570
namespace ns_BGSInventoryList_RemoveItem {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lk;
    BSAutoWriteLock(BSReadWriteLock* l) : lk(l) { lk->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lk) lk->UnlockWrite();
    }
};

class TESObjectREFR;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Handle(o) {}
};

class BGSInventoryItem {
public:
    void* object;
    void* stack;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    void RemoveFast(uint32_t index, uint32_t count);
};

namespace BGSInventoryListEvent {
struct Event {
    uint16_t type;
    uint16_t pad02;
    uint32_t ownerHandle;
    void* object;
    uint32_t zero;
    uint32_t index;

    Event(uint16_t t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> owner, void* obj, uint32_t z, uint32_t idx)
        : type(t), ownerHandle(owner.handle), object(obj), zero(z), index(idx) {}
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& ev);
};

class BGSInventoryInterface {
public:
    void HandleItemRemoval(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> owner, uint32_t index, uint32_t newSize);
};

extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> items;
    uint32_t pad70;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ownerHandle;
    BSReadWriteLock lock;
};

void BGSInventoryList_RemoveItem(BGSInventoryList* self, uint32_t index) {
    BSAutoWriteLock guard(&self->lock);
    if (index < self->items.size) {
        void* obj = static_cast<BGSInventoryItem*>(self->items.data)[index].object;
        BGSInventoryListEvent::Event ev(3, self->ownerHandle, obj, 0, index);
        self->Notify(ev);
        self->items.RemoveFast(index, 1);
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->HandleItemRemoval(self->ownerHandle, index, self->items.size);
    }
}
}   // namespace ns_BGSInventoryList_RemoveItem

// @f4 0x1401adc30
namespace ns_BGSInventoryList_lambda_6706c004_operator_call {
class HandleManager;
class ExtraDataList;
class BGSEquipSlot;
class TESBoundObject;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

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
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;   // name is a guess
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown8;    // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex aiEquipIndex) const;   // src: PC_PDB_2019 0x1403fe4f0
};

class BGSInventoryItem
{
public:
    void SetEquipState(bool abEquipped, const ExtraDataList* apExtra, const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abUnknown1, bool abUnknown2);   // src: PC_PDB_2019 0x1401a6fd0

    TESBoundObject* pObject;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 for TESObjectREFR).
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

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// The lambda's enclosing class (the function is in BGSInventoryList.cpp); only the owner handle at +0x74 is used.
class BGSInventoryList
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint32_t uiUnknown70;   // meaning unknown
    BSPointerHandle<TESObjectREFR> hOwner;
};

struct lambda_6706c0046e2f7160a7798cee567b09b0
{
    TESBoundObject*& rpObject;
    BGSInventoryList* pThis;
    ExtraDataList*& rpExtra;
    BGSEquipIndex& rEquipIndex;
    unsigned int& ruiStackID;
    bool& rbFlag;

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const;
};

// src: PC_PDB_2019 0x1401adc30
BSContainer::ForEachResult lambda_6706c0046e2f7160a7798cee567b09b0::operator()(BGSInventoryItem& arItem) const
{
    if (arItem.pObject == rpObject)
    {
        NiPointer<TESObjectREFR> spowner;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pThis->hOwner, spowner);
        if (spowner)
            arItem.SetEquipState(true, rpExtra, spowner->GetEquipSlot(rEquipIndex), ruiStackID, rbFlag, false);
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSInventoryList_lambda_6706c004_operator_call

// @f4 0x1401ae910
namespace ns_BSTArray_Add_ExtraDataList {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third);
};

class ExtraDataList;
class TESBoundObject;

// src: PC_PDB_2019
class BGSInventoryItem {
public:
    // src: PC_PDB_2019
    BGSInventoryItem(TESBoundObject*, ExtraDataList*, unsigned int);

    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1401ae910
template <>
template <>
uint32_t BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject*, ExtraDataList*, unsigned int>(TESBoundObject* first, ExtraDataList* second, unsigned int third)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSInventoryItem));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSInventoryItem*>(data) + index) BGSInventoryItem(first, second, third);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ExtraDataList

// @f4 0x1401afbd0
namespace ns_BGSInventoryList_ForEach_SaveGameFunctor {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class BGSSaveFormBuffer;

class SaveGameFunctor
{
public:
    BGSSaveFormBuffer* pSaveGameBuffer;
};

class BGSInventoryItem
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void ForEach(SaveGameFunctor& arFunctor) const;

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }};

// src: PC_PDB_2019 0x1401afbd0 (BGSInventoryList::ForEach<SaveGameFunctor>; a member template, so placeholder name)
void BGSInventoryList::ForEach(SaveGameFunctor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (const BGSInventoryItem& item : *this)
        item.SaveGame(arFunctor.pSaveGameBuffer);
}
}   // namespace ns_BGSInventoryList_ForEach_SaveGameFunctor

// @f4 0x1401afc60
namespace ns_TESContainer_ForEachContainerObject_lambda_3e19872c {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer {
    void* pFiles;
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class TESBoundObject : public TESForm {};
// TESForm::GetFormComponent, mutable overload.
BaseFormComponent* TESForm_GetFormComponent_2(TESForm*, unsigned);

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class A, class B, class C> unsigned Add(A, B, C);
};

class TBO_InstanceData;
class BSExtraData;
class BaseExtraList {
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};
class BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLockCount;
};
class BSIntrusiveRefCounted {
    unsigned uiRefCount;
};
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t, unsigned int, bool);
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList();
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject*, bool);
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct INSTANCE_FILTER;
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent {
public:
    BSTArray<Item*> items;
    static bool CreateInstanceDataForObjectAndExtra(TESBoundObject&, ExtraDataList&, const INSTANCE_FILTER*, bool);
};
} }

namespace BGSInventoryListEvent { class Event; }
template<class T> class BSTEventSink;
template<class Event> class BSTEventSource {
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class BGSInventoryItem;
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    BSTArray<BGSInventoryItem> Items; // inferred name
    void AddItem(TESBoundObject*, unsigned, ExtraDataList*, unsigned short);
};

class ContainerObject {
public:
    int iCount;
    TESBoundObject* pObject;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned uiNumContainerObjects;
    template<class F> BSContainer::ForEachResult ForEachContainerObject(const F& arFunc) const;
};

struct lambda_3e19872cdd7ba1f74cc79c25dd728fb9 {
    BGSInventoryList* pThis;
    BSContainer::ForEachResult operator()(const ContainerObject* entry) const {
        if (entry) {
            typedef BGSMod::Template::Items Items;
            Items* templates = static_cast<Items*>(TESForm_GetFormComponent_2(entry->pObject, 'TJBO'));
            if (templates && templates->items.size) {
                for (int i = 0; i < entry->iCount; ++i) {
                    ExtraDataList* extra = new ExtraDataList;
                    Items::CreateInstanceDataForObjectAndExtra(*entry->pObject, *extra, 0, false);
                    extra->CreateInstanceData(entry->pObject, true);
                    pThis->AddItem(entry->pObject, 1, extra, 0);
                }
            } else if (entry->pObject->cFormType != 0x38) {
                ExtraDataList* extra = new ExtraDataList;
                unsigned count = entry->iCount;
                pThis->Items.Add(entry->pObject, extra, count < 1 ? 1u : count);
            }
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1401afc60
template<class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc) const {
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (unsigned i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
template BSContainer::ForEachResult TESContainer::ForEachContainerObject(const lambda_3e19872cdd7ba1f74cc79c25dd728fb9&) const;
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3e19872c
