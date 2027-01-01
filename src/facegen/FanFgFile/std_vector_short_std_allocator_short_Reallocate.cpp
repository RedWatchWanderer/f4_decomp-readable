#define _HAS_EXCEPTIONS 0
#include "f4_common.h"
#include <new>
#include "NewOverloads.h"

#include <vector>

// src: PC_PDB_2019 0x142933470
template void std::vector<short, std::allocator<short> >::_Reallocate(size_t _Count);
