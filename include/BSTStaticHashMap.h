// BSTStaticHashMap.h: BSTStaticHashMap<K, V, iSize>, a BSTHashMap whose table of iSize entries is part of the map itself. One definition
// for all its types.
// src: PC_PDB_2019 (the type records: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTHashMap.h"

template<class Entry, int iSize> struct StaticAllocator
{
    Entry* Allocate(unsigned int auiCount) const { return reinterpret_cast<Entry*>(const_cast<char*>(Buffer)); }
    void Deallocate(Entry* apBlock) const {}

    char Buffer[iSize * sizeof(Entry)];
};

template<class K, class V, int iSize, template<class> class HashPolicy> struct BSTStaticHashMapBase
{
    template<class Entry> struct Allocator : StaticAllocator<Entry, iSize> {};
    template<class Key, class Value> struct ScatterTableType : BSTScatterTable<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy, Allocator, iSize> {};
};

template<class K, class V, int iSize, template<class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTStaticHashMap : public BSTHashMap<K, V, BSTStaticHashMapBase<K, V, iSize, HashPolicy>::template ScatterTableType>
{
};
