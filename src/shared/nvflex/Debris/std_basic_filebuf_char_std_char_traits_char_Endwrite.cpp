#include "f4_common.h"
#include "NewOverloads.h"

#include <fstream>
#include "GameOperatorNew.h"

// src: PC_PDB_2019 0x140261f30
template bool std::basic_filebuf<char, std::char_traits<char> >::_Endwrite();
