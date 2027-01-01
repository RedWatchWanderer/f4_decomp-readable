#include "shared/bnet_types.h"

typedef std::move_iterator<std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> >::iterator> MoveIterator;

// Moves characters into the dynamic buffer of a wide text.
// src: PC_PDB_2019 0x142609c80
template wchar_t* std::_Uninit_copy<MoveIterator, wchar_t*, bnet::_impl::StdAllocator<wchar_t> >(
    MoveIterator, MoveIterator, wchar_t*, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >&, std::_Nonscalar_ptr_iterator_tag);
