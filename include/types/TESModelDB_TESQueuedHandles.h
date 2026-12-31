// TESModelDB::TESQueuedHandles: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/BSModelDB_QueuedHandles.h"

namespace TESModelDB {
class TESQueuedHandles : public BSModelDB::QueuedHandles
{
public:
    virtual ~TESQueuedHandles();
};
}   // namespace TESModelDB
