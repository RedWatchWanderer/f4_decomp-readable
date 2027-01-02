#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include <xstring>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x141486310
template void std::allocator<std::string>::construct<std::string, std::string&>(std::string*, std::string&);
