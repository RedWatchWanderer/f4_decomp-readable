#include "f4_common.h"
#include "NewOverloads.h"
#define _HAS_EXCEPTIONS 0
#include <map>

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
// The engine routes global new/delete to its MemoryManager in this unit.

typedef std::map<const char*, std::pair<long, double> > Map;

// src: PC_PDB_2019 0x14025aad0
template Map::mapped_type& Map::operator[](const Map::key_type& _Keyval);
