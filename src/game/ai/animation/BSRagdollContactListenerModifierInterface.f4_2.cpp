// Functions of game/ai/animation/BSRagdollContactListenerModifierInterface in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140f9d3a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_ef047d21_bool {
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

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage; the top bit says the local buffer is in use)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + size); }

    // Out of line; the instances over anonymous-namespace types bind by address (see below).
    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::QBuffer()));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::QBuffer()));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::QBuffer()) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

class NiAVObject;
class hkbContext;

// src: PC_PDB_2019 (BShkbAnimationGraph)
class BShkbAnimationGraph
{
public:
    NiAVObject* GetTarget() const { return GetTargetImpl(); }

private:
    NiAVObject* GetTargetImpl() const;
};

namespace BShkbAnimationGraphHelpers
{
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}

// The target object of the graph a behavior context belongs to.
inline NiAVObject* GetTarget(const hkbContext& arContext)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    return pGraph ? pGraph->GetTarget() : 0;
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ContactListenerData, 88 bytes: an object at 0x30, the owner it belongs to at 0x38)
    struct ContactListenerData
    {
        char cData00[0x30];
        void* pObject;   // 0x30
        void* pOwner;    // 0x38
        char cData40[0x18];
    };

}

// `anonymous namespace'::RevertRagdollState and the two BSTArray<ContactListenerData> removals: their names carry the
// anonymous namespace, so they are bound by address.
void RevertRagdollState_ContactListenerData_NiAVObject(ContactListenerData& arData, NiAVObject* apTarget);
void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >* apArray, uint32_t auiIndex, uint32_t auiCount);
void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast(BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >* apArray, uint32_t auiIndex, uint32_t auiCount);

template <>
inline void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Remove(uint32_t auiIndex, uint32_t auiCount)
{
    BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove(this, auiIndex, auiCount);
}

template <>
inline void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::RemoveFast(uint32_t auiIndex, uint32_t auiCount)
{
    BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast(this, auiIndex, auiCount);
}

// The lambda that reverts and removes the first listener data of an owner (the graph's target is passed when the
// data has no object of its own).
class lambda_ef047d217904173c4d6b9bc3181264e2
{
public:
    BSContainer::ForEachResult operator()(ContactListenerData& arEntry, bool& rbRemove) const
    {
        rbRemove = arEntry.pOwner == pOwner;
        if (rbRemove)
        {
            if (arEntry.pObject)
                RevertRagdollState_ContactListenerData_NiAVObject(arEntry, 0);
            else
                RevertRagdollState_ContactListenerData_NiAVObject(arEntry, GetTarget(*pContext));
        }
        return rbRemove ? BSContainer::Stop : BSContainer::Continue;
    }

    void* pOwner;
    const hkbContext* pContext;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140f9d3a0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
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

template void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::ConditionalRemove<lambda_ef047d217904173c4d6b9bc3181264e2>(
    const lambda_ef047d217904173c4d6b9bc3181264e2& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ef047d21_bool
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
