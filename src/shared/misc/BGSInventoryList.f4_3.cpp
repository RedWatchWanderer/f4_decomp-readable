// Functions of shared/misc/BGSInventoryList in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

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
