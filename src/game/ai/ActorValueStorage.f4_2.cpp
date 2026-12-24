// Functions of game/ai/ActorValueStorage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "Setting.h"

// @f4 0x140e25c40
namespace ns_ActorValueStorage_SetBaseActorValue {
class TESFile;
struct TESFileContainer {
    TESFile** files;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};

class ActorValueInfo : public TESForm {};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template <class First, class Second>
struct BSTTuple {
    BSTTuple(First aFirst, Second aSecond) : first(aFirst), second(aSecond) {}
    First first;
    Second second;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};

struct Modifiers;

class ActorValueStorage {
public:
    void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    BSTArray<BSTTuple<unsigned int, float> > BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers> > ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e25c40
void ActorValueStorage::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AVLock);
    typedef BSTTuple<unsigned int, float> Entry;
    for (Entry& value : BaseValuesA) {
        if (value.first == arInfo.iFormID) {
            value.second = afValue;
            return;
        }
    }

    unsigned int formID = arInfo.iFormID;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BaseValuesA);
    unsigned int index = BaseValuesA.AddUninitialized(allocator, BaseValuesA.capacity, sizeof(Entry));
    if (index != ~0u)
        new (static_cast<Entry*>(BaseValuesA.data) + index) Entry(formID, afValue);
}
}   // namespace ns_ActorValueStorage_SetBaseActorValue
