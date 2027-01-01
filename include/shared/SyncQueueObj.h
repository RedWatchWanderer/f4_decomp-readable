#pragma once
#include "f4_common.h"

class SyncQueueObj
{
public:
    // src: PC_PDB_2019
    enum SYNC_STATUS
    {
        SYNC_OK,
        SYNC_WAIT,
        SYNC_FAIL,
    };

    virtual ~SyncQueueObj();
    virtual int QueuedSync();

    volatile long uiRefCount;   // +08
};
