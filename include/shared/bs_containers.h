#pragma once
// The game's own string and its array on the heap, as classes with constructors and destructors
// (src: PC_PDB_2019: bases, members, methods; of the methods, those that the source uses).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

#include <limits.h>
#include <new>
#include <string.h>
#include <utility>

inline unsigned int BSMAX(unsigned int aLeft, unsigned int aRight) { return aLeft > aRight ? aLeft : aRight; }
inline unsigned int BSMIN(unsigned int aLeft, unsigned int aRight) { return aLeft < aRight ? aLeft : aRight; }
inline size_t BSMIN(size_t aLeft, size_t aRight) { return aLeft < aRight ? aLeft : aRight; }

template <class T, int Size> class DynamicMemoryManagementPol
{
    static const size_t MAX_COUNT = static_cast<size_t>(-1) / sizeof(T);    // name guessed

protected:
    // Memory for auiCount characters; the number that there is room for, 0 when there is no memory.
    size_t Allocate(size_t auiCount, T*& arpMemory)
    {
        if (auiCount > MAX_COUNT)
            auiCount = MAX_COUNT;
        arpMemory = new T[auiCount];
        return arpMemory ? auiCount : 0;
    }
    void Deallocate(T*& arpMemory)
    {
        delete[] arpMemory;
        arpMemory = nullptr;
    }
};

template <class T, int Size = -1, template <class, int> class Policy = DynamicMemoryManagementPol>
class BSStringT : private Policy<T, Size>
{
public:
    BSStringT() { Init(); }
    BSStringT(const T* apString)
    {
        Init();
        Set(apString);
    }
    BSStringT(const BSStringT& arString)
    {
        Init();
        Set(arString.QString());
    }
    ~BSStringT()
    {
        if (pString)
            Deallocate(pString);
    }

    BSStringT& operator=(const T* apString)
    {
        Set(apString);
        return *this;
    }

    const T* QString() const { return pString ? pString : ""; }
    size_t QMaxLength() const { return sMaxLen; }

    // Copies apString, or its first auiMaxLen characters when that is not 0. False: the string is empty now.
    bool Set(const T* apString, size_t auiMaxLen = 0)
    {
        size_t uistrLen = apString ? strlen(apString) : 0;
        if (auiMaxLen == 0)
            auiMaxLen = uistrLen + 1;
        else
            ++auiMaxLen;

        T* poldString = pString;
        if (auiMaxLen > QMaxLength())
        {
            SetMaxLength(Allocate(auiMaxLen, pString));
            auiMaxLen = BSMIN(QMaxLength(), auiMaxLen);
        }
        if (auiMaxLen <= uistrLen)
            uistrLen = auiMaxLen - 1;

        if (pString)
        {
            if (apString)
            {
                if (QMaxLength() >= 1)
                {
                    CopyFrom(0, apString, uistrLen);
                    pString[uistrLen] = 0;
                    SetLength(uistrLen);
                }
                else
                {
                    SetLength(0);
                }
            }
            else if (auiMaxLen)
            {
                pString[0] = 0;
                SetLength(0);
            }
            else
            {
                Init();
            }
            if (poldString != pString && poldString)
                Deallocate(poldString);
        }
        return uistrLen != 0;
    }

protected:
    void SetLength(size_t auiLength) { sLen = auiLength <= USHRT_MAX ? static_cast<unsigned short>(auiLength) : static_cast<unsigned short>(USHRT_MAX); }
    void SetMaxLength(size_t auiLength) { sMaxLen = auiLength <= USHRT_MAX ? static_cast<unsigned short>(auiLength) : static_cast<unsigned short>(USHRT_MAX); }

    // Puts auiCount characters of apSource at auiStart; the two may overlap.
    void CopyFrom(size_t auiStart, const T* apSource, size_t auiCount)
    {
        T* pdestStart = pString + auiStart;
        const size_t uidestElem = BSMIN(QMaxLength() - auiStart, auiCount);
        const T* psrcEnd = apSource + auiCount;
        const T* pdestEnd = pdestStart + uidestElem;
        if (psrcEnd > pdestStart && pdestEnd > apSource)
            memmove_s(pdestStart, uidestElem * sizeof(T), apSource, auiCount * sizeof(T));
        else
            memcpy_s(pdestStart, uidestElem * sizeof(T), apSource, auiCount * sizeof(T));
    }

private:
    void Init()
    {
        pString = nullptr;
        SetLength(0);
        SetMaxLength(0);
    }

    T* pString;                // 0x0
    unsigned short sLen;       // 0x8
    unsigned short sMaxLen;    // 0xa
};

template <class T> class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

template <class T> class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(pCurrent); }
    T* operator->() const { return const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
    typedef BSTArrayAllocatorFunctor<Allocator> AllocatorFunctor;    // name guessed

public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiCount) { InitialReserve(auiCount); }
    BSTArray(unsigned int auiAllocSize, unsigned int auiSize) { InitialSetup(auiAllocSize, auiSize); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin();
    BSTArrayConstIterator<T> begin() const;
    BSTArrayIterator<T> end();
    BSTArrayConstIterator<T> end() const;

    unsigned int QSize() const { return size; }
    bool SetAllocSize(unsigned int auiCount)
    {
        return BSTArrayBase::SetAllocSize(AllocatorFunctor(this), Allocator::QAllocSize(), auiCount, sizeof(T));
    }
    T& GetFirst() { return *QBuffer(); }
    T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    // False when there is no memory; the array is unchanged then.
    bool SetSize(unsigned int auiSize)
    {
        bool bres = true;
        if (auiSize == 0)
        {
            Clear(false);
        }
        else if (auiSize == size)
        {
            bres = true;
        }
        else if (auiSize > Allocator::QAllocSize())
        {
            if (Allocator::QAllocSize() == 0)
                bres = Allocator::Allocate(auiSize, sizeof(T));
            else
                bres = Allocator::Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (bres)
                ConstructDefaultItems(size, auiSize - size);
        }
        else if (auiSize < size)
        {
            DestructItems(auiSize, size - auiSize);
        }
        else
        {
            ConstructDefaultItems(size, auiSize - size);
        }
        if (bres)
            size = auiSize;
        return bres;
    }

    // Adds a copy of arValue at the end; the index, or -1 when there is no memory.
    unsigned int Add(const T& arValue)
    {
        unsigned int iindex = AddUninitialized();
        if (iindex != -1)
            ConstructItems<const T&>(iindex, 1, arValue);
        return iindex;
    }

    // The same with an element made from aP0.
    template <class P0> unsigned int Add(P0 aP0)
    {
        unsigned int iindex = AddUninitialized();
        if (iindex != -1)
            ConstructItems<P0>(iindex, 1, aP0);
        return iindex;
    }

    // The same with a value that may be moved; here the original does not test the index.
    unsigned int Add(T&& arrValue)
    {
        unsigned int iindex = AddUninitialized();
        T* ploc = QBuffer() + iindex;
        new (ploc) T(std::move(arrValue));
        return iindex;
    }

    // abFreeMemory: name guessed
    void Clear(bool abFreeMemory)
    {
        if (QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(Allocator::QBuffer()); }

    bool InitialReserve(unsigned int auiCount) { return BSTArrayBase::InitialReserve(AllocatorFunctor(this), auiCount, sizeof(T)); }
    // Makes auiSize elements, with room for auiAllocSize.
    bool InitialSetup(unsigned int auiAllocSize, unsigned int auiSize)
    {
        size = 0;
        const unsigned int allocSize = BSMAX(auiAllocSize, auiSize);
        const bool bres = InitialReserve(allocSize);
        if (bres && auiSize)
        {
            ConstructDefaultItems(0, auiSize);
            size = auiSize;
        }
        return bres;
    }
    unsigned int AddUninitialized() { return BSTArrayBase::AddUninitialized(AllocatorFunctor(this), Allocator::QAllocSize(), sizeof(T)); }
    void ConstructDefaultItems(unsigned int auiIndex, unsigned int auiCount)
    {
        T* ploc = QBuffer() + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i, ++ploc)
            new (ploc) T;
    }
    template <class P0> void ConstructItems(unsigned int auiIndex, unsigned int auiCount, P0 aP0)
    {
        T* ploc = QBuffer() + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i, ++ploc)
            new (ploc) T(aP0);
    }
    void DestructItems(unsigned int auiIndex, unsigned int auiCount)
    {
        T* ploc = QBuffer() + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i, ++ploc)
            ploc->~T();
    }
};

template <class T, class Allocator> BSTArrayIterator<T> BSTArray<T, Allocator>::begin()
{
    return BSTArrayIterator<T>(size ? QBuffer() : nullptr);
}

template <class T, class Allocator> BSTArrayConstIterator<T> BSTArray<T, Allocator>::begin() const
{
    return BSTArrayConstIterator<T>(size ? QBuffer() : nullptr);
}

template <class T, class Allocator> BSTArrayIterator<T> BSTArray<T, Allocator>::end()
{
    return BSTArrayIterator<T>(size ? QBuffer() + size : nullptr);
}

template <class T, class Allocator> BSTArrayConstIterator<T> BSTArray<T, Allocator>::end() const
{
    return BSTArrayConstIterator<T>(size ? QBuffer() + size : nullptr);
}

typedef BSStringT<char> BSString;
