// BSTArray.inl: the member functions of BSTArray<T, Allocator>, one definition for all of them (the original has them in bscore/BSTArray.inl).
// Include it after the element types; a function of the game is then one line, for example
//   template void BSTArray<Actor*, BSTArrayHeapAllocator>::Clear(bool);
// Names and parameters are those of the original type records (1.10.155). The bodies compile to the game's own copies.
#pragma once
#include <new>
#include "BSTArray_inst.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTArrayConstIterator.h"

#if defined(BSTARRAYCTORS_SPECIAL_MEMBERS)
template<class T0, class T1> BSTArray<T0, T1>::BSTArray()
{
}

template<class T0, class T1> BSTArray<T0, T1>::BSTArray(unsigned int auiReserveSize)
{
    InitialReserve(auiReserveSize);
}

template<class T0, class T1> BSTArray<T0, T1>::BSTArray(unsigned int auiReserveSize, unsigned int auiInitialSize)
{
    InitialSetup(auiReserveSize, auiInitialSize);
}

template<class T0, class T1> BSTArray<T0, T1>::BSTArray(const BSTArray& arCopy)
{
    InitialReserve(arCopy.size);
    for (unsigned int i = 0; i < arCopy.size; ++i)
        Add(arCopy[i]);
}

template<class T0, class T1> BSTArray<T0, T1>::~BSTArray()
{
    Clear(true);
}
#endif

#if defined(BSTARRAYITERATORS_SPECIAL_MEMBERS)
template<class T0, class T1> BSTArrayIterator<T0> BSTArray<T0, T1>::begin() { return BSTArrayIterator<T0>(size == 0 ? 0 : static_cast<T0*>(this->QBuffer())); }
template<class T0, class T1> BSTArrayConstIterator<T0> BSTArray<T0, T1>::begin() const { return BSTArrayConstIterator<T0>(size == 0 ? 0 : static_cast<const T0*>(this->QBuffer())); }
template<class T0, class T1> BSTArrayIterator<T0> BSTArray<T0, T1>::end() { return BSTArrayIterator<T0>(size == 0 ? 0 : static_cast<T0*>(this->QBuffer()) + size); }
template<class T0, class T1> BSTArrayConstIterator<T0> BSTArray<T0, T1>::end() const { return BSTArrayConstIterator<T0>(size == 0 ? 0 : static_cast<const T0*>(this->QBuffer()) + size); }
#endif

template<class T0, class T1> void BSTArray<T0, T1>::ConstructDefaultItems(unsigned int auiStartIndex, unsigned int auiCount)
{
    T0* pItem = static_cast<T0*>(this->QBuffer()) + auiStartIndex;
    for (unsigned int i = 0; i < auiCount; ++i)
    {
        new (pItem) T0;
        ++pItem;
    }
}

template<class T0, class T1> void BSTArray<T0, T1>::ConstructItems(unsigned int auiStartIndex, unsigned int auiCount, const T0& arItem)
{
    T0* pItem = static_cast<T0*>(this->QBuffer()) + auiStartIndex;
    for (unsigned int i = 0; i < auiCount; ++i, ++pItem)
        new (pItem) T0(arItem);
}

template<class T0, class T1> void BSTArray<T0, T1>::DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
{
    T0* pItem = static_cast<T0*>(this->QBuffer()) + auiStartIndex;
    for (unsigned int i = 0; i < auiCount; ++i)
    {
        pItem->~T0();
        ++pItem;
    }
}

template<class T0, class T1> void BSTArray<T0, T1>::MoveItems(unsigned int auiDestIndex, unsigned int auiSrcIndex, unsigned int auiCount)
{
    BSTArrayBase::MoveItems(this->QBuffer(), auiDestIndex, auiSrcIndex, auiCount, sizeof(T0));
}

template<class T0, class T1> bool BSTArray<T0, T1>::InitialReserve(unsigned int auiCount)
{
    BSTArrayAllocatorFunctor<T1> kFunctor(this);
    return BSTArrayBase::InitialReserve(kFunctor, auiCount, sizeof(T0));
}

template<class T0, class T1> bool BSTArray<T0, T1>::SetAllocSize(unsigned int auiCount)
{
    unsigned int uiAllocSize = this->QAllocSize();
    BSTArrayAllocatorFunctor<T1> kFunctor(this);
    return BSTArrayBase::SetAllocSize(kFunctor, uiAllocSize, auiCount, sizeof(T0));
}

template<class T0, class T1> unsigned int BSTArray<T0, T1>::AddUninitialized()
{
    unsigned int uiAllocSize = this->QAllocSize();
    BSTArrayAllocatorFunctor<T1> kFunctor(this);
    return BSTArrayBase::AddUninitialized(kFunctor, uiAllocSize, sizeof(T0));
}

template<class T0, class T1> bool BSTArray<T0, T1>::InsertUninitialized(unsigned int auiIndex)
{
    unsigned int uiAllocSize = this->QAllocSize();
    void* pBuffer = this->QBuffer();
    BSTArrayAllocatorFunctor<T1> kFunctor(this);
    return BSTArrayBase::InsertUninitialized(kFunctor, pBuffer, uiAllocSize, auiIndex, sizeof(T0));
}

template<class T0, class T1> bool BSTArray<T0, T1>::SetSize(unsigned int auiNewSize)
{
    bool bSuccess = true;
    if (auiNewSize == 0)
    {
        Clear(false);
    }
    else if (auiNewSize == size)
    {
        bSuccess = true;
    }
    else if (auiNewSize > this->QAllocSize())
    {
        if (this->QAllocSize() == 0)
            bSuccess = T1::Allocate(auiNewSize, sizeof(T0));
        else
            bSuccess = T1::Reallocate(auiNewSize, size, 0, 0, sizeof(T0));
        if (bSuccess)
            ConstructDefaultItems(size, auiNewSize - size);
    }
    else if (auiNewSize < size)
    {
        DestructItems(auiNewSize, size - auiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, auiNewSize - size);
    }
    if (bSuccess)
        size = auiNewSize;
    return bSuccess;
}

template<class T0, class T1> unsigned int BSTArray<T0, T1>::Add()
{
    unsigned int uiIndex = AddUninitialized();
    if (uiIndex != 0xffffffff)
        new (static_cast<T0*>(this->QBuffer()) + uiIndex) T0;
    return uiIndex;
}

#if defined(BSTARRAYTEMPLATES_SPECIAL_MEMBERS)
template<class T0, class T1> template<class P0, class P1> void BSTArray<T0, T1>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1)
{
    T0* ploc = static_cast<T0*>(this->QBuffer()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) T0(aP0, aP1);
}

template<class T0, class T1> template<class P0, class P1> unsigned int BSTArray<T0, T1>::Add(P0 aP0, P1 aP1)
{
    unsigned int uiindex = AddUninitialized();
    if (uiindex != static_cast<unsigned int>(-1))
        ConstructItems<P0, P1>(uiindex, 1, aP0, aP1);
    return uiindex;
}
#endif

template<class T0, class T1> unsigned int BSTArray<T0, T1>::Add(const T0& arItem)
{
    unsigned int uiIndex = AddUninitialized();
    if (uiIndex != 0xffffffff)
        new (static_cast<T0*>(this->QBuffer()) + uiIndex) T0(arItem);
    return uiIndex;
}

template<class T0, class T1> unsigned int BSTArray<T0, T1>::Add(T0&& arItem)
{
    unsigned int uiIndex = AddUninitialized();      // (the original does not look for a failure here)
    new (static_cast<T0*>(this->QBuffer()) + uiIndex) T0(static_cast<T0&&>(arItem));
    return uiIndex;
}

template<class T0, class T1> bool BSTArray<T0, T1>::Insert(unsigned int auiIndex, const T0& arItem)
{
    bool bSuccess = InsertUninitialized(auiIndex);
    if (bSuccess)
        new (static_cast<T0*>(this->QBuffer()) + auiIndex) T0(arItem);
    return bSuccess;
}

template<class T0, class T1> bool BSTArray<T0, T1>::Insert(unsigned int auiIndex, T0&& arItem)
{
    bool bSuccess = InsertUninitialized(auiIndex);
    if (bSuccess)
        new (static_cast<T0*>(this->QBuffer()) + auiIndex) T0(static_cast<T0&&>(arItem));
    return bSuccess;
}

template<class T0, class T1> void BSTArray<T0, T1>::Remove(unsigned int auiIndex, unsigned int auiCount)
{
    if (auiCount == size)
    {
        Clear(false);
    }
    else
    {
        DestructItems(auiIndex, auiCount);
        MoveItems(auiIndex, auiIndex + auiCount, size - auiIndex - auiCount);
        size -= auiCount;
    }
}

template<class T0, class T1> void BSTArray<T0, T1>::RemoveFast(unsigned int auiIndex, unsigned int auiCount)
{
    DestructItems(auiIndex, auiCount);
    unsigned int uiTail = size - auiIndex - auiCount;
    unsigned int uiMoved = uiTail < auiCount ? uiTail : auiCount;
    MoveItems(auiIndex, size - uiMoved, uiMoved);
    size -= auiCount;
}

#if defined(BSTARRAYMEMBERS_SPECIAL_MEMBERS)
template<class T0, class T1> unsigned int BSTArray<T0, T1>::QAllocSize() const { return T1::QAllocSize(); }

template<class T0, class T1> unsigned int BSTArray<T0, T1>::GetIndex(BSTArrayIterator<T0> aWhere)
{
    return static_cast<unsigned int>(aWhere.item - static_cast<T0*>(this->QBuffer()));
}

template<class T0, class T1> BSTArrayIterator<T0> BSTArray<T0, T1>::RemoveAt(BSTArrayIterator<T0> aWhere)
{
    unsigned int iindex = GetIndex(aWhere);
    Remove(iindex, 1);
    return BSTArrayIterator<T0>(size == 0 ? 0 : static_cast<T0*>(this->QBuffer()) + iindex);
}

template<class T0, class T1> BSTArrayIterator<T0> BSTArray<T0, T1>::RemoveFast(BSTArrayIterator<T0> aWhere)
{
    unsigned int iindex = GetIndex(aWhere);
    RemoveFast(iindex, 1);
    return BSTArrayIterator<T0>(size == 0 ? 0 : static_cast<T0*>(this->QBuffer()) + iindex);
}

template<class T0, class T1> template<class P0> void BSTArray<T0, T1>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
{
    T0* pitems = static_cast<T0*>(this->QBuffer()) + aiStartIndex;
    for (unsigned int uiindex = 0; uiindex < aiCount; ++uiindex)
        new (pitems + uiindex) T0(aP0);
}
#endif

template<class T0, class T1> void BSTArray<T0, T1>::Clear(bool abFreeMemory)
{
    if (this->QBuffer())
    {
        DestructItems(0, size);
        if (abFreeMemory)
            T1::Deallocate();
        size = 0;
    }
}

template<class T0, class T1> bool BSTArray<T0, T1>::InitialSetup(unsigned int auiReserveSize, unsigned int auiInitialSize)
{
    unsigned int uiCount = auiReserveSize > auiInitialSize ? auiReserveSize : auiInitialSize;
    size = 0;
    bool bSuccess = InitialReserve(uiCount);
    if (bSuccess && auiInitialSize != 0)
    {
        ConstructDefaultItems(0, auiInitialSize);
        size = auiInitialSize;
    }
    return bSuccess;
}

template<class T0, class T1> const T0& BSTArray<T0, T1>::operator[](unsigned int auiIndex) const { return static_cast<const T0*>(this->QBuffer())[auiIndex]; }
template<class T0, class T1> T0& BSTArray<T0, T1>::operator[](unsigned int auiIndex) { return static_cast<T0*>(this->QBuffer())[auiIndex]; }
template<class T0, class T1> const T0& BSTArray<T0, T1>::GetAt(unsigned int auiIndex) const { return static_cast<const T0*>(this->QBuffer())[auiIndex]; }
template<class T0, class T1> void BSTArray<T0, T1>::SetAt(unsigned int auiIndex, const T0& arItem) { static_cast<T0*>(this->QBuffer())[auiIndex] = arItem; }
template<class T0, class T1> T0& BSTArray<T0, T1>::GetFirst() { return static_cast<T0*>(this->QBuffer())[0]; }
template<class T0, class T1> const T0& BSTArray<T0, T1>::GetFirst() const { return static_cast<const T0*>(this->QBuffer())[0]; }
template<class T0, class T1> T0& BSTArray<T0, T1>::GetLast() { return static_cast<T0*>(this->QBuffer())[size - 1]; }
template<class T0, class T1> const T0& BSTArray<T0, T1>::GetLast() const { return static_cast<const T0*>(this->QBuffer())[size - 1]; }
template<class T0, class T1> void BSTArray<T0, T1>::RemoveFirst() { Remove(0, 1); }
template<class T0, class T1> void BSTArray<T0, T1>::RemoveLast() { Remove(size - 1, 1); }
