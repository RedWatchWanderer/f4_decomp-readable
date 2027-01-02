// BSTCommonMessageQueue, BSTCommonScrapHeapMessageQueue: the engine's message queues, class templates
// src: PDB 1.10.155 type records (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "shared/BSTMessageQueue.h"

class ScrapHeap;

// a queue with a lock; what holds the elements is left to the derived class
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    // virtual functions in vftable order
    virtual ~BSTCommonMessageQueue();
    virtual bool Push(const T &);
    virtual bool TryPush(const T &);
    virtual bool Pop(T &);
    virtual bool TryPop(T &);

protected:
    bool TryLock() const;
    void Unlock() const;
    virtual bool DoTryPush(const T &);
    virtual bool DoTryPop(T &);

public:
    unsigned int uiLock;   // 0x8
};   // 0x10

// one element in the list of a BSTCommonScrapHeapMessageQueue
template <class T>
struct BSScrapHeapQueueElem
{
public:
    BSScrapHeapQueueElem<T> *pNext;   // 0x0
    T Elem;   // 0x8
};

// a queue that takes its elements from a scrap heap
template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    virtual ~BSTCommonScrapHeapMessageQueue();
    BSTCommonScrapHeapMessageQueue(ScrapHeap *);
    BSTCommonScrapHeapMessageQueue();
    void SetScrapHeap(ScrapHeap *);
    bool QEmpty() const;

protected:
    virtual bool DoTryPush(const T &);
    virtual bool DoTryPop(T &);

public:
    ScrapHeap *pScrapHeap;   // 0x10
    BSScrapHeapQueueElem<T> *pHead;   // 0x18
    BSScrapHeapQueueElem<T> **ppTail;   // 0x20
};   // 0x28
