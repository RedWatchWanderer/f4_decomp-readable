// BSResource_IEntryDB.h: BSResource::IEntryDB, what all resource databases have in common (bsresource/BSResourceEntryDB.h)
// src: PDB 1.10.155 (names, types, places and signatures)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"

namespace BSResource {
// Entries that wait for something, in the order in which they came
template <class T> struct EntryQueue
{
    BSNonReentrantSpinLock Lock;   // 0x00
    T* pHead;                      // 0x08
    T** ppTail;                    // 0x10
};

template <class T, unsigned int N> struct EntryBucketQueue
{
    EntryQueue<T> Buckets[N];
    volatile unsigned int uiStep;
};

class IEntryDB
{
public:
    class NotifyLoadDone;

    // Is told when a database has released the entries that nobody uses any more
    class PostFlushNotify
    {
    public:
        virtual ~PostFlushNotify();
        virtual bool DoOnNotify() = 0;
        virtual void DoOnFinalize() = 0;

        unsigned int State;        // 0x08
        PostFlushNotify* pNext;    // 0x10
    };

    virtual ~IEntryDB();
    virtual void CancelLoads() = 0;
    virtual void FlushReleases() = 0;
    virtual bool DoLoadIfSameOrBetter(unsigned int) = 0;
    virtual void DoMergeLoadsFromTo(unsigned int, unsigned int) = 0;
    virtual unsigned int UserFlush(NotifyLoadDone*, unsigned int) = 0;

    EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 0x08
};
}
