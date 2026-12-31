// QueuedReference: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/QueuedModel.h"

class NiNode;

class QueuedReference : public QueuedModel
{
public:
    virtual ~QueuedReference();
    virtual void UseDistant3D();
    virtual void AttachDistant3D(NiNode *);
    virtual void FinishAttach();
    virtual bool BackgroundClone();
};
