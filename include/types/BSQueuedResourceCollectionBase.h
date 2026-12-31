// BSQueuedResourceCollectionBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "shared/QueuedFile.h"

class BSQueuedResourceCollectionBase : public QueuedFile
{
public:
    virtual ~BSQueuedResourceCollectionBase();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush();
    virtual void DoClearHandles();
    virtual unsigned int DoOnRequeue(int, int);
    virtual unsigned int DoGetBusyHandleCount();
    virtual void DoForceLoad();
};
