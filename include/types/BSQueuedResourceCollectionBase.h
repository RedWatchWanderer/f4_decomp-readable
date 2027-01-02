// BSQueuedResourceCollectionBase: class
// src: PDB 1.10.155 (the bases, the members and the new virtual functions; the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "BSResource_IEntryDB.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "shared/QueuedFile.h"

class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual ~BSQueuedResourceCollectionBase();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush() = 0;
    virtual void DoClearHandles() = 0;
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY, IO_TASK_PRIORITY) = 0;
    virtual unsigned int DoGetBusyHandleCount() = 0;
    virtual void DoForceLoad() = 0;
    virtual bool DoOnNotify();
    virtual void DoOnFinalize();

    unsigned int uiBusyCount;             // 0x78
    IO_TASK_PRIORITY ePreviousPriority;   // 0x7C
    bool bWarnOnError;                    // 0x80
};
