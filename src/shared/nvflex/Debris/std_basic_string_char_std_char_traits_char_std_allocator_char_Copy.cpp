#include "f4_common.h"
#include "NewOverloads.h"

#define _HAS_EXCEPTIONS 0
#include <string>
#include <new>

// src: PC_PDB_2019 0x140261de0
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;