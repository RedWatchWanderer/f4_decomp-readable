// BSTSingletonExplicit.h: BSTSingletonExplicit<T>, the empty base of a class with one object that is set up by hand.
// src: PC_PDB_2019 (the type records and the names of the functions and of their static pointer)
#pragma once
#include "f4_common.h"

template<class T> class BSTSingletonExplicit
{
public:
    static T& QInstance() { return *QinstancePtr(); }
    static bool QInitialized();

protected:
    BSTSingletonExplicit();
    ~BSTSingletonExplicit();

private:
    static T*& QinstancePtr()
    {
        static T* pInstanceS;
        return pInstanceS;
    }
};
