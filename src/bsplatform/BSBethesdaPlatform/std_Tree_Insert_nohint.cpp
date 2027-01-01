#include "f4_common.h"
#include <map>
#include "MemoryManager.h"

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

namespace BSPlatform {
    class BSAsyncRequestBase;
}

typedef std::map<unsigned __int64, BSPlatform::BSAsyncRequestBase*> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x142577df0
template Tree::_Pairib Tree::_Insert_nohint<Map::value_type&, Tree::_Nodeptr>(bool, Map::value_type&, Tree::_Nodeptr);
