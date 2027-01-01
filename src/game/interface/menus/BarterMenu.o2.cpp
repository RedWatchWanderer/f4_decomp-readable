// Functions of game/interface/menus/BarterMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray.inl"

// @f4 0x140b03c00  bscore/BSTArray.inl:745
class TESBoundObject;
template bool BSTArray<TESBoundObject const*, BSTArrayHeapAllocator>::Insert(unsigned int, const TESBoundObject* const&);

// @f4 0x140b03c70  bscore/BSTArray.inl:1024
class TESBoundObject;
template bool BSTArray<TESBoundObject const*, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
