#include "f4_common.h"
#include <list>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x14025cd00 (std::_List_alloc<...pair<double, double>...>::_Buynode0)
// std::_List_alloc<0, _List_base_types<pair<double, double>>>::_Buynode0: allocates a list node through the engine's
// operator new and links it to next/prev (or to itself for the head). The engine builds its STL without
// exceptions, so the try/catch of the library source is not there.

inline void* __cdecl operator new(size_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

namespace std
{
typedef _List_base_types<pair<double, double>, allocator<pair<double, double> > > PairListTypes;
}

// The real target is std::_List_alloc<0, PairListTypes>::_Buynode0. VC2012 does not emit an explicit specialization
// of that in-class member as its own function, so it is written under its placeholder with the object passed in.

typedef std::_List_alloc<0, std::PairListTypes> PairListAlloc;
PairListAlloc::_Nodeptr std_List_alloc_Buynode0(PairListAlloc* self, PairListAlloc::_Nodeptr _Next, PairListAlloc::_Nodeptr _Prev)
{
    PairListAlloc::_Nodeptr _Pnode = self->_Getal().allocate(1);
    if (_Next == PairListAlloc::_Nodeptr())
    {
        _Next = _Pnode;
        _Prev = _Pnode;
    }
    self->_Getal().construct(std::addressof(self->_Nextnode(_Pnode)), _Next);
    self->_Getal().construct(std::addressof(self->_Prevnode(_Pnode)), _Prev);
    return (_Pnode);
}
