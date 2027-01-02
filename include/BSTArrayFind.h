// BSTArrayFind.h: the search for an element of a BSTArray
// src: PC_PDB_2019 (names, template arguments in their order, and parameters)
#pragma once
#include "BSTArray.inl"

template<class T0, class T1> struct ArrayEqualFunctor
{
    bool operator()(const T0& arFirst, const T1& arSecond) const { return arFirst == arSecond; }
};

// the index of the first element that equals the value, from auiStart on, or -1
template<class T, class ComparisonFunctor, class Alloc, class U>
unsigned int Find(const BSTArray<T, Alloc>& arArray, const U& arValue, unsigned int auiStart, const ComparisonFunctor& arComparison)
{
    unsigned int uiretIndex = static_cast<unsigned int>(-1);
    for (unsigned int uiindex = auiStart, uisize = arArray.size; uiindex < uisize && uiretIndex == static_cast<unsigned int>(-1); ++uiindex)
    {
        if (arComparison(arArray[uiindex], arValue))
            uiretIndex = uiindex;
    }
    return uiretIndex;
}

template<class T, class Alloc, class U> unsigned int Find(const BSTArray<T, Alloc>& arArray, const U& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, U>());
}

template<class T, class ComparisonFunctor, class Alloc, class U>
bool IsInArray(const BSTArray<T, Alloc>& arArray, const U& arValue, const ComparisonFunctor& arComparison)
{
    return Find(arArray, arValue, 0, arComparison) != static_cast<unsigned int>(-1);
}

template<class T, class Alloc, class U> bool IsInArray(const BSTArray<T, Alloc>& arArray, const U& arValue)
{
    return IsInArray(arArray, arValue, ArrayEqualFunctor<T, U>());
}
