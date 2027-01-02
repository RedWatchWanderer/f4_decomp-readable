#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <map>
#include "NewOverloads.h"


typedef std::map<const char*, double> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x1402732d0
template Tree::_Nodeptr std::_Tree_alloc<0, std::_Tree_base_types<Map::value_type, Map::allocator_type> >::_Buyheadnode();
