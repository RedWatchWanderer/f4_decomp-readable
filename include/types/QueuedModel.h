// QueuedModel: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/TESModelDB_TESQueuedHandles.h"

class QueuedModel : public TESModelDB::TESQueuedHandles
{
public:
    virtual ~QueuedModel();
    virtual void QueueModels();
    virtual void DoAttach();
};
