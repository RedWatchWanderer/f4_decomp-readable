#define _HAS_EXCEPTIONS 0   // the library functions of the game are the ones without exception handling
#include "f4_common.h"
#include <sstream>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x1414a0690
template std::string std::basic_stringbuf<char>::str() const;
