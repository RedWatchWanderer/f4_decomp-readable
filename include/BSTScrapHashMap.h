// BSTScrapHashMap.h: a BSTHashMap whose table lives in the scrap heap of the thread that made it (in the original:
// bscore/bstscraphashmap.h). Names and parameters are those of the original type records (1.10.155).
#pragma once
#include "BSTHashMap.h"

// Allocate and Deallocate need its definition: include types/ScrapHeap.h where they are used.
class ScrapHeap;

template<class Entry> class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pThreadScrapHeap(MemoryManager::Instance().GetThreadScrapHeap()) {}
    ~BSTScatterTableScrapAllocator() {}
    Entry* Allocate(unsigned int auiCount) const { return static_cast<Entry*>(pThreadScrapHeap->Allocate(sizeof(Entry) * auiCount, 16)); }
    void Deallocate(Entry* apTable) const { pThreadScrapHeap->Deallocate(apTable); }

    ScrapHeap* pThreadScrapHeap;
};

template<class K, class V> class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    BSTDefaultScrapScatterTable() {}
    BSTDefaultScrapScatterTable(unsigned int auiSize) : BSTDefaultScrapScatterTable::TableBase(auiSize) {}
};

template<class K, class V> class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > >
{
public:
    BSTScrapHashMap() {}
    BSTScrapHashMap(unsigned int auiBaseSize) : BSTScrapHashMap::MapBase(auiBaseSize) {}
    BSTScrapHashMap(const BSTScrapHashMap& arSource) : BSTScrapHashMap::MapBase(arSource) {}
    ~BSTScrapHashMap() {}
};
