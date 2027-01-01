#include "shared/bnet_json.h"
#include <algorithm>

// Orders the values of a JSON object by their keys.
struct lessThanKey
{
    bool operator()(const bnet::ElementNode& arLeft, const bnet::ElementNode& arRight) const;
};

// src: PC_PDB_2019 0x1426df460
template void std::_Pop_heap_0<bnet::ElementNode*, bnet::ElementNode, lessThanKey>(
    bnet::ElementNode*, bnet::ElementNode*, lessThanKey, bnet::ElementNode*);
