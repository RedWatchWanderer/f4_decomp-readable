#pragma once
#include "f4_common.h"

class SyncQueueObj
{
public:
    virtual ~SyncQueueObj();
    virtual int QueuedSync();

    volatile long uiRefCount;   // +08
};
