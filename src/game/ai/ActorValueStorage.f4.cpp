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

// @f4 0x140e25d20
namespace ns_ActorValueStorage_RemoveBaseActorValue {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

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

// src: PC_PDB_2019 (ActorValueInfo: a form; its form id at 0x14)
class ActorValueInfo
{
public:
    virtual ~ActorValueInfo();

    char cData08[0xc];
    unsigned int uiFormID;   // 0x14
};

// One stored actor value: the form id of its ActorValueInfo and the value.
struct ActorValueStorageEntry
{
    unsigned int uiFormID;
    float fValue;
};

// src: PC_PDB_2019 (ActorValueStorage: the base values at 0, the lock at 0x30)
class ActorValueStorage
{
public:
    void RemoveBaseActorValue(const ActorValueInfo& arInfo);

    BSTArray<ActorValueStorageEntry> BaseValues;       // 0x00
    BSTArray<ActorValueStorageEntry> ModifiedValues;   // 0x18
    BSReadWriteLock Lock;                              // 0x30
};

// Removes the base value of the actor value.
// src: PC_PDB_2019 0x140e25d20
void ActorValueStorage::RemoveBaseActorValue(const ActorValueInfo& arInfo)
{
    BSAutoWriteLock kLock(&Lock);
    BaseValues.ConditionalRemove([&](const ActorValueStorageEntry& arEntry, bool& rbRemove) -> BSContainer::ForEachResult
    {
        rbRemove = arEntry.uiFormID == arInfo.uiFormID;
        return BSContainer::Continue;
    }, false);
}
}   // namespace ns_ActorValueStorage_RemoveBaseActorValue

// @f4 0x140e25e30
namespace ns_ActorValueStorage_ClearBaseValues {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern "C" __declspec(thread) uint32_t etMemContextS_2;

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS_2) {
        etMemContextS_2 = id;
    }
    ~AutoMemContext() {
        etMemContextS_2 = prev;
    }
    uint32_t prev;
};

struct Target : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint8_t unk14[0x1c];
    BSReadWriteLock lock;

    void Fn();
};

void Target::Fn() {
    AutoMemContext ctx(0x65);
    AutoWriteLock guard(&lock);
    if (data) {
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_ActorValueStorage_ClearBaseValues

// @f4 0x140e25f50
namespace ns_ActorValueStorage_AddModifiers {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class ActorValueInfo {
public:
    char cPad[0x14];
    uint32_t uiFormID;
};

struct Modifiers {
    Modifiers() { for (int i = 0; i < 3; ++i) fModifiers[i] = 0.0f; }
    Modifiers(const Modifiers& r) { for (int i = 0; i < 3; ++i) fModifiers[i] = r.fModifiers[i]; }
    float fModifiers[3];
};

template <class K, class V>
struct BSTTuple {
    BSTTuple(const K& k) : first(k) {}
    K first;
    V second;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return (T*)this->data; }
    T* end() { if (!size) return 0; return (T*)this->data + size; }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* p = (T*)this->data + uiIndex;
            if (p) new (p) T(item);
        }
        return uiIndex;
    }
};

class ActorValueStorage {
public:
    Modifiers* AddModifiers(const ActorValueInfo& arInfo);

    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator> ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e25f50
Modifiers* ActorValueStorage::AddModifiers(const ActorValueInfo& arInfo)
{
    BSAutoWriteLock kLock(&AVLock);
    Modifiers* pResult = 0;
    for (BSTTuple<unsigned int, Modifiers>* p = ModifiersA.begin(), *e = ModifiersA.end(); p != e; ++p) {
        if (p->first == arInfo.uiFormID) {
            pResult = &p->second;
            break;
        }
    }
    if (!pResult) {
        MemoryContextScope kScope(0x65);
        BSTTuple<unsigned int, Modifiers> kitem(arInfo.uiFormID);
        BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>& kArray = ModifiersA;
        uint32_t uiIndex = kArray.Add(kitem);
        pResult = &ModifiersA[uiIndex].second;
    }
    return pResult;
}
}   // namespace ns_ActorValueStorage_AddModifiers

// @f4 0x140e261f0
namespace ns_ActorValueStorage_SaveGame {
// src: PC_PDB_2019, actor value array element type
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: PC_PDB_2019, array iterator type
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* entry = nullptr) : entry(entry) {}

    bool operator!=(const BSTArrayIterator& other) const { return entry != other.entry; }
    T& operator*() const { return *entry; }
    BSTArrayIterator& operator++() {
        ++entry;
        return *this;
    }

private:
    // src: reasoned name for the current array element
    T* entry;
};

// src: PC_PDB_2019, actor value array type
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: reasoned name for the array's iterator bounds
    class Range {
    public:
        Range(T* first, T* last) : first(first), last(last) {}

        BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(first); }
        BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(last); }

    private:
        T* first;
        T* last;
    };

    Range GetRange() {
        T* last = nullptr;
        T* first = last;
        if (this->size) {
            first = static_cast<T*>(this->data);
            last = first + this->size;
        }
        return Range(first, last);
    }

    Range GetBaseRange() {
        T* first = nullptr;
        T* last;
        if (this->size) {
            first = static_cast<T*>(this->data);
        }
        if (this->size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + this->size;
        }
        return Range(first, last);
    }

};

// src: PC_PDB_2019, lock type and method names
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    // src: reasoned names for the lock's owner and state
    uint32_t writerThread;
    uint32_t lockState;
};

// src: PC_PDB_2019, read-lock policy
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) {
        lock.LockForRead();
    }

    static void Unlock(T& lock) {
        lock.UnlockRead();
    }
};

// src: PC_PDB_2019, save buffer type and method names
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(unsigned int formID, unsigned int offset);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int value, unsigned int offset);

    // src: reasoned name for the typed append operation
    void SaveFloat(const float& source) {
        const uint32_t currentPosition = position;
        const float value = source;
        const uint32_t nextPosition = currentPosition + static_cast<uint32_t>(sizeof(value));
        if (nextPosition > capacity) {
            ExpandBuffer(nextPosition);
        }
        *reinterpret_cast<float*>(buffer + position) = value;
        position = nextPosition;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

    // src: reasoned names for the save buffer and its write cursor
    unsigned char* buffer;
    uint32_t capacity;
    uint32_t position;
};

// src: PC_PDB_2019, save buffer inheritance
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

// src: PC_PDB_2019, actor value modifier type
struct Modifiers {
    // src: reasoned name for the three modifier values
    float values[3];
};

// src: PC_PDB_2019, actor value storage layout
class ActorValueStorage {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    BSTArray<BSTTuple<unsigned int, float>> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>> ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e261f0
void ActorValueStorage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(AVLock);

    const unsigned int baseValueOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (const auto& entry : BaseValuesA.GetBaseRange()) {
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        apSaveGameBuffer->SaveFloat(entry.second);
    }
    apSaveGameBuffer->SaveVariableSizedValue(BaseValuesA.size, baseValueOffset);

    const unsigned int modifierOffset = apSaveGameBuffer->StartVariableSizedValue();
    for (const auto& entry : ModifiersA.GetRange()) {
        apSaveGameBuffer->SaveFormID(entry.first, 0);
        for (size_t index = 0; index < 3; ++index) {
            apSaveGameBuffer->SaveFloat(entry.second.values[index]);
        }
    }
    apSaveGameBuffer->SaveVariableSizedValue(ModifiersA.size, modifierOffset);
}
}   // namespace ns_ActorValueStorage_SaveGame

// @f4 0x140e266b0
namespace ns_ActorValueStorage_ClearData {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern "C" __declspec(thread) uint32_t etMemContextS_2;

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS_2) {
        etMemContextS_2 = id;
    }
    ~AutoMemContext() {
        etMemContextS_2 = prev;
    }
    uint32_t prev;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

extern "C" void ActorValueStorage_ClearBaseValues(void* self);

struct Target {
    uint8_t unk00[0x18];
    Arr arr;
    BSReadWriteLock lock;

    void Fn();
};

void Target::Fn() {
    AutoMemContext ctx(0x65);
    AutoWriteLock guard(&lock);
    arr.clear();
    ActorValueStorage_ClearBaseValues(this);
}
}   // namespace ns_ActorValueStorage_ClearData

// @f4 0x140e26990
namespace ns_BSTArray_ConditionalRemove_lambda_5d249a7d_bool {
struct Elem { uint32_t id; uint32_t pad[3]; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x140e26990
void Array::ForEachRemovable(Ctx& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_5d249a7d_bool

// @f4 0x140e26ae0
namespace ns_BSTArray_ConditionalRemove_lambda_71264f54_bool {
struct Elem { uint32_t id; uint32_t pad; };
struct Inner { uint8_t pad00[0x14]; uint32_t targetId; };
struct Ctx {
    Inner* inner;
    int operator()(const Elem& e, bool& remove) const {
        remove = (e.id == inner->targetId);
        return 1;
    }
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    struct Iter {
        Elem* ptr;
        Iter(Elem* p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates array entries and removes elements matching the context identifier.
// src: PC_PDB_2019 0x140e26ae0
void Array::ForEachRemovable(Ctx& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Elem));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_71264f54_bool
