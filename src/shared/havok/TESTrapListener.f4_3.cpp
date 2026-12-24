// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140640c60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActiveTriggers_IsRefInTrigger {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

class BSPrecisionTimer {
public:
    static int64_t GetTimer();
};

class BSPrecisionTimeStamp {
public:
    BSPrecisionTimeStamp() { Reset(); }
    void Reset() { ticks = BSPrecisionTimer::GetTimer(); }
    int64_t ticks;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocatorCore() : capacity(0), local(1) {}
    void Deallocate();
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        uint32_t inlineBodyID;
    };
};

class TriggerBodyArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~TriggerBodyArray() {
        if (local || heap) {
            Deallocate();
            size = 0;
        }
    }
};

namespace ActiveTriggers {
struct TrapTriggerInfo {
    RefHandle trigger;
    RefHandle ref;
    TriggerBodyArray bodies;
    BSPrecisionTimeStamp timestamp;

    TrapTriggerInfo(RefHandle trigger, RefHandle ref) : trigger(trigger), ref(ref) {
        timestamp.Reset();
    }
};

bool CompareTrapTriggerInfo(const TrapTriggerInfo&, const TrapTriggerInfo&);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* buffer() const { return static_cast<const T*>(data); }
};

template <class Key, class Compare, class Allocator, class T>
inline uint32_t Find(const BSTArray<T, Allocator>& array, const Key& key, uint32_t start, Compare& compare) {
    uint32_t found = UINT32_MAX;
    const uint32_t count = array.size;
    uint32_t i = start;
    if (i < count) {
        // Q14: Cache the entry buffer only for a nonempty search range.
        const T* entries = array.buffer();
        do {
            if (found != UINT32_MAX)
                break;
            if (compare(entries[i], key))
                found = i;
        } while (++i < count);
    }
    return found;
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;

namespace ActiveTriggers {

// src: PC_PDB_2019 0x140640c60
bool IsRefInTrigger(RefHandle ahRef, RefHandle ahTrigger) {
    TrapTriggerInfo temp(ahTrigger, ahRef);
    return Find(ActiveTriggers_ActiveTriggersA, temp, 0, CompareTrapTriggerInfo) != UINT32_MAX;
}
}
}   // namespace ns_ActiveTriggers_IsRefInTrigger
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140640db0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActiveTriggers_GetNumRefsInTrigger {
#define BSTARRAY_SPECIAL_MEMBERS

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR;

template <int OffsetBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        isLocal = 1;
    }
    void* QBuffer() { return isLocal ? inlineData : heapData; }

    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    union {
        void* heapData;
        char inlineData[Bytes];
    };
};

struct hknpBodyId;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(const BSTArray& other);
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

struct TrapInfo {
    typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;

    TrapInfo(const Handle& handle) : trigger(handle), time(BSPrecisionTimer::GetTimer())
    {
        time = BSPrecisionTimer::GetTimer();
    }

    Handle trigger;
    Handle reference;
    BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > bodies;
    __int64 time;
};

struct TrapInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    class iterator {
    public:
        iterator(TrapInfo* ap) : p(ap) {}
        TrapInfo& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        TrapInfo* p;
    };
    iterator begin() { return iterator(size == 0 ? 0 : (TrapInfo*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (TrapInfo*)data + size); }
};

extern TrapInfoArray ActiveTriggers_ActiveTriggersA;

namespace ActiveTriggers {

// src: PC_PDB_2019 0x140640db0
unsigned int GetNumRefsInTrigger(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTrigger)
{
    unsigned int count = 0;
    TrapInfo temp(ahTrigger);
    TrapInfoArray::iterator pIter = ActiveTriggers_ActiveTriggersA.begin();
    TrapInfoArray::iterator pEnd = ActiveTriggers_ActiveTriggersA.end();
    for (; pIter != pEnd; ++pIter) {
        TrapInfo curInfo = *pIter;
        if (curInfo.trigger == temp.trigger)
            ++count;
    }
    return count;
}

}
}   // namespace ns_ActiveTriggers_GetNumRefsInTrigger
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140642710
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_ActiveTriggers_RemoveFoundTrigger_bool {
#define BSTARRAY_SPECIAL_MEMBERS

// The small-array allocator: a local buffer of N bytes until the array outgrows it.  src: PC_PDB_2019 (class names)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
};

template <int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return uiLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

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
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
    }
};

class HandleManager;
class TESObjectREFR;

// src: RTTI (BSHandleRefObject: the reference count of a form; the low 10 bits hold the references)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    uint32_t QHandleEntryIndex() const { return (uint32_t)uiRefCount >> 11; }

    long uiRefCount;  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes; AsReference in virtual slots 0x32 and 0x33)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31();
    virtual TESObjectREFR* AsReference();               // the overloads sit in reverse order: const at 0x32
    virtual const TESObjectREFR* AsReference() const;   // 0x32

    static TESForm* GetFormByNumericID(uint32_t auiFormID);  // src: PC_PDB_2019 0x140152c90

    void* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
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

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arPtr)
    {
        const uint32_t uiBits = arHandle.uiHandle;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & 0x1FFFFF;
            const uint32_t uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->QHandleEntryIndex() != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

template <class T>
inline bool operator==(const BSPointerHandle<T>& arLhs, const BSPointerHandle<T>& arRhs)
{
    return arLhs.uiHandle == arRhs.uiHandle;
}

namespace TESObjectREFR_Events
{
void SendTriggerLeave(const NiPointer<TESObjectREFR>& arspTrigger, const NiPointer<TESObjectREFR>& arspTarget);
}

namespace ActiveTriggers
{
// One trap trigger: the trigger, the reference inside it, and a small array (layout from the game's code; names reasoned).
struct TrapTriggerInfo
{
    BSPointerHandle<TESObjectREFR> hTrigger;                                          // 0x00
    BSPointerHandle<TESObjectREFR> hTarget;                                           // 0x04
    BSTArray<BSPointerHandle<TESObjectREFR>, BSTSmallArrayHeapAllocator<8> > kData;   // 0x08
    void* pUnknown20;                                                                 // 0x20 (not read here)
};

// Removes the entries of one trigger, telling the reference it left.  src: PC_PDB_2019 (RemoveFoundTrigger, hRemoveTrigger)
struct RemoveFoundTrigger
{
    BSContainer::ForEachResult operator()(const TrapTriggerInfo& arInfo, bool& abShouldDelete)
    {
        abShouldDelete = arInfo.hTrigger == hRemoveTrigger;
        if (abShouldDelete == true)
        {
            NiPointer<TESObjectREFR> spTrigger;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arInfo.hTrigger, spTrigger);
            NiPointer<TESObjectREFR> spTarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arInfo.hTarget, spTarget);
            if (spTrigger && spTarget)
                TESObjectREFR_Events::SendTriggerLeave(spTrigger, spTarget);
        }
        return BSContainer::kContinue;
    }

    const BSPointerHandle<TESObjectREFR> hRemoveTrigger;
};
}

// src: PC_PDB_2019 0x140642710
template void BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator>::ConditionalRemove<ActiveTriggers::RemoveFoundTrigger>(
    ActiveTriggers::RemoveFoundTrigger& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_ActiveTriggers_RemoveFoundTrigger_bool
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
