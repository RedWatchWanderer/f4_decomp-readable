// hkRefPtr<TYPE>: a pointer that holds a reference to its object
// src: PDB 1.10.155 type records (the same in every instance). Declarations only.
#pragma once
#include "f4_common.h"
#ifndef HK_MASKTOCMP_F   // hkPlanarPrelude.h already provides the class
template<class TYPE> class hkRefPtr
{
public:
    hkRefPtr(TYPE *);
    hkRefPtr(const hkRefPtr &);
    hkRefPtr();
    ~hkRefPtr();

    TYPE *m_pntr;   // 0x0
};
#endif
