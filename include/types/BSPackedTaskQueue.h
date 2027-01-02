// BSPackedTaskQueue: class, a queue of packed tasks and the function that carries them out
// src: PDB 1.10.155 type record (members, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "shared/BSTCommonScrapHeapMessageQueue.h"
#include "types/BSPackedTask.h"

class ScrapHeap;

class BSPackedTaskQueue
{
public:
    BSPackedTaskQueue(ScrapHeap *, void (*)(const BSPackedTask &));
    ~BSPackedTaskQueue();
    bool Enqueue(const BSPackedTask &);
    bool Process();
    void Kill();
    bool QEmpty() const;

    BSTCommonScrapHeapMessageQueue<BSPackedTask> Queue;   // 0x0
    void (*pUnpackFunc)(const BSPackedTask &);   // 0x28
};   // 0x30
