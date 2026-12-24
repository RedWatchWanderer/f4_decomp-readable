// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140b0e9c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_ae555a86_bool {
#define BSTARRAY_SPECIAL_MEMBERS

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
    T* operator->() const { return pItem; }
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

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

private:
    // Adds one element's room at the end; returns its index (-1 when the array could not grow).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
    }

public:
    // Appends a copy of the item; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(Allocator::data) + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    __forceinline BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle: the id of an inventory entry)
    struct Handle
    {
        ~Handle() throw();

        unsigned int uiID;
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the entry's handle and its stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle invHandle;
    BSTSmallArray<unsigned int, 2> stackIndex;   // 0x08
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryInterface; windows.h renames GetObject to GetObjectA)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;   // the inventory interface singleton

// src: PC_PDB_2019 (InvInterfaceStateChangeEvent)
struct InvInterfaceStateChangeEvent
{
    unsigned int uiType;    // 1: an entry was removed
    unsigned int uiIndex;   // its index
};

// src: PC_PDB_2019 (BSTEventSource<T>)
template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

// The lambda that drops the entries whose object no longer exists, reporting each removed entry's index to the event
// source (the index counts the entries kept so far).
class lambda_ae555a8627ab86319699225258c7636f
{
public:
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry, bool& rbRemove) const
    {
        rbRemove = BSTSingletonSDMBase_pinstanceS_49->GetObjectA(arEntry.invHandle.uiID) == 0;
        if (rbRemove)
        {
            const unsigned int uiIndex = *puiIndex;
            const InvInterfaceStateChangeEvent kEvent = { 1, uiIndex };
            pEventSource->Notify(kEvent);
        }
        else
            ++*puiIndex;
        return BSContainer::Continue;
    }

    void* pOwner;
    unsigned int* puiIndex;
    BSTEventSource<InvInterfaceStateChangeEvent>* pEventSource;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140b0e9c0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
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

template void BSTArray<InventoryUserUIInterfaceEntry>::ConditionalRemove<lambda_ae555a8627ab86319699225258c7636f>(const lambda_ae555a8627ab86319699225258c7636f& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ae555a86_bool
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b0f620
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_626af7a8 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObject
{
};

class TESBoundObject : public TESObject
{
};

class ExtraDataList
{
public:
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t T_LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer()
    {
        return bLocal ? static_cast<void*>(aLocal) : pHeap;
    }

    uint32_t QAllocSize() const
    {
        return uiCapacity;
    }

    bool HasAllocated() const
    {
        return bLocal != 0 || pHeap != 0;
    }

    union
    {
        uint8_t aLocal[T_LOCAL_SIZE];
        void* pHeap;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->HasAllocated())
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T* begin()
    {
        T* p = 0;
        if (this->size)
        {
            p = static_cast<T*>(this->QBuffer());
        }
        return p;
    }

    T* end()
    {
        if (!this->size)
        {
            return 0;
        }
        return static_cast<T*>(this->QBuffer()) + this->size;
    }

    uint32_t push_back(const T& arValue)
    {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pSlot)
            {
                ::new (pSlot) T(arValue);
            }
        }
        return uiIndex;
    }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t aStackHeader[0x10];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        ExtraDataList* pExtra;
    };

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}

class TESContainer
{
public:
    static bool IsGold(const TESObject* apObject);
};

struct QuickContainerGroupedStack
{
    const BGSInventoryItem::Stack* pStack;
    BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > aStackIDs;
};

// The item filter the grouping lambda consults: one virtual test per stack.
class InventoryStackFilter
{
public:
    virtual bool operator()(const BGSInventoryItem& arItem, uint16_t auiStackIndex) const;
};

// The stack-grouping lambda that tests each ungrouped stack against a filter.
struct lambda_626af7a893d60168d168f63050b8f707
{
    BSTArray<QuickContainerGroupedStack, BSScrapArrayAllocator>& rGroupedStacks;
    uint16_t& rStackIndex;
    const InventoryStackFilter& rFilter;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        bool bFound = false;
        for (QuickContainerGroupedStack& rEntry : rGroupedStacks)
        {
            const ExtraDataList* pOther = rEntry.pStack->pExtra;
            if (!arStack.pExtra->CompareListForUI(*pOther))
            {
                rEntry.aStackIDs.push_back(rStackIndex);
                bFound = true;
            }
        }

        if (!bFound)
        {
            if (rFilter(rItem, rStackIndex))
            {
                QuickContainerGroupedStack kEntry;
                kEntry.pStack = &arStack;
                kEntry.aStackIDs.push_back(rStackIndex);
                rGroupedStacks.push_back(kEntry);
            }
        }

        ++rStackIndex;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b0f620
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_626af7a893d60168d168f63050b8f707>(
    const lambda_626af7a893d60168d168f63050b8f707& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData.pObject;
    while (eResult == BSContainer::kContinue)
    {
        if (!pStack)
        {
            break;
        }
        eResult = arFunctor(*pStack);
        pStack = pStack->spNextStack.pObject;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_626af7a8
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
