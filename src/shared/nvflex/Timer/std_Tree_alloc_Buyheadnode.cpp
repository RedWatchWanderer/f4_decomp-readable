#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <map>
#include "MemoryManager.h"

// The engine routes global new/delete to its MemoryManager in this unit.
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
inline void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

typedef std::map<const char*, double> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x1402732d0
template Tree::_Nodeptr std::_Tree_alloc<0, std::_Tree_base_types<Map::value_type, Map::allocator_type> >::_Buyheadnode();
