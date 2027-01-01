#include "shared/umbra_containers.h"

namespace Umbra {
// Joins sets; each key gets an index, and each set is a tree of indices.
template <class Key> class UnionFind : public Base
{
public:
    UnionFind(Allocator* allocator = NULL);
    ~UnionFind() {}

private:
    Hash<Key, int> m_indices;    // 0x08, names guessed
    Array<int> m_parents;        // 0x30
    Array<int> m_ranks;          // 0x48
};
}

// src: PC_PDB_2019 0x1428e62c0 (the destructor)
template class Umbra::UnionFind<unsigned int>;
