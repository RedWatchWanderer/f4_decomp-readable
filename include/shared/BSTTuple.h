// BSTTuple.h: the engine's pair of two values (members First and Second, constructors and assignment as in the original type records, 1.10.155).
#pragma once
#include "f4_common.h"

template<class T0, class T1> struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const T0& arFirst, const T1& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : First(arOther.First), Second(arOther.Second) {}
    BSTTuple& operator=(const BSTTuple& arOther) { Set(arOther); return *this; }
    void Set(const BSTTuple& arOther)
    {
        if (this != &arOther)
        {
            First = arOther.First;
            Second = arOther.Second;
        }
    }

    T0 First;
    T1 Second;
};
