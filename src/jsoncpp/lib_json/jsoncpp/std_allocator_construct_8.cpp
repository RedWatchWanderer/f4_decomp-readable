#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include <xstring>
#include <xmemory>
#include "GameOperatorNew.h"
// src: PC_PDB_2019 0x141491d30
template void std::allocator<std::string>::construct(std::string*, const std::string&);
