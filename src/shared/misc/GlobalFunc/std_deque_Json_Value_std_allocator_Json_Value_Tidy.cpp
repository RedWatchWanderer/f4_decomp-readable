#include "f4_common.h"
#include "NewOverloads.h"
#include <deque>

namespace Json
{
	class Value;
}

// src: PC_PDB_2019 0x1401d2120
template void std::deque<Json::Value*>::_Tidy();
