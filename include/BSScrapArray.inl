// BSScrapArray.inl: BSScrapArray<T>, a BSTArray on the scrap heap (names and parameters from the original type records, 1.10.155).
// Needs #define BSTARRAYCTORS_SPECIAL_MEMBERS, BSTARRAY_SPECIAL_MEMBERS and BSSCRAPARRAY_SPECIAL_MEMBERS before the first #include.
#pragma once
#include "BSScrapArray.h"
#include "BSTArray.inl"

#if defined(BSTARRAYCTORS_SPECIAL_MEMBERS)
template<class T0> class BSScrapArray : public BSTArray<T0, BSScrapArrayAllocator>
{
public:
    BSScrapArray();
    explicit BSScrapArray(unsigned int auiReserveSize);
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize);
    BSScrapArray(const BSScrapArray& arCopy);
    ~BSScrapArray();
};

template<class T0> BSScrapArray<T0>::BSScrapArray()
{
}

template<class T0> BSScrapArray<T0>::BSScrapArray(unsigned int auiReserveSize) : BSTArray<T0, BSScrapArrayAllocator>(auiReserveSize)
{
}

template<class T0> BSScrapArray<T0>::BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize) : BSTArray<T0, BSScrapArrayAllocator>(auiReserveSize, auiInitialSize)
{
}

template<class T0> BSScrapArray<T0>::BSScrapArray(const BSScrapArray& arCopy) : BSTArray<T0, BSScrapArrayAllocator>(arCopy)
{
}

template<class T0> BSScrapArray<T0>::~BSScrapArray()
{
}
#endif
