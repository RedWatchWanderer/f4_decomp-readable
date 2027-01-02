#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <string>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x1402627d0
template std::basic_string<char, std::char_traits<char>, std::allocator<char> >&
std::basic_string<char, std::char_traits<char>, std::allocator<char> >::assign(const char* _Ptr, size_t _Count);
