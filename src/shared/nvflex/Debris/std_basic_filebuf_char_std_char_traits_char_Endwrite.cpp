#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include "MemoryManager.h"


#include <fstream>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x140261f30
template bool std::basic_filebuf<char, std::char_traits<char> >::_Endwrite();
