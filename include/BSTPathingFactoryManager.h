// BSTPathingFactoryManager.h: BSTPathingFactoryManager<T, RefCount, iSize>, the factories of the path finding objects with one base, by number;
// it also reads such objects from a stream and writes them. One definition for all its types.
// src: PC_PDB_2019 (the type records: base, methods and their parameters). The records name BSTSmartPointerPathingFactoryManager<T, iSize>
// without its definition; its base is inferred: the constructors of its factories use this manager with the same T and iSize.
#pragma once
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"
#include "BSTSmartPointer.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;

template<class T, template<class> class RefCount, int iSize> class BSTPathingFactoryManager : public BSTCreateFactoryManager<unsigned int, T, iSize>
{
public:
    static bool Read(BSPathingStreamRead&, BSTSmartPointer<T, RefCount>&);
    static bool Write(BSPathingStreamWrite&, const BSTSmartPointer<T, RefCount>&);
};

template<class T, int iSize> class BSTSmartPointerPathingFactoryManager : public BSTPathingFactoryManager<T, BSTSmartPointerIntrusiveRefCount, iSize>
{
};
