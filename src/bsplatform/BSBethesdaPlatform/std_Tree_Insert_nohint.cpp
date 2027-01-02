#include "f4_common.h"
#include <map>
#include "NewOverloads.h"


namespace BSPlatform {
    class BSAsyncRequestBase;
}

typedef std::map<unsigned __int64, BSPlatform::BSAsyncRequestBase*> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x142577df0
template Tree::_Pairib Tree::_Insert_nohint<Map::value_type&, Tree::_Nodeptr>(bool, Map::value_type&, Tree::_Nodeptr);
