#include <memory>
#include <intrin.h>
#include "MemoryManager.h"
#include "types/NiNode.h"

extern void BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(void*);


namespace {
class QueuedNodeAttaches {
    NiNode* node;
    void* context;
    struct AttachQueue {
        void* pHead;
    } attaches;
public:
    ~QueuedNodeAttaches() throw()
    {
        BSTObjectArena_QueuedAttachData_BSTObjectArenaHeapAlloc_128_dtor(&attaches);
        if (node)
            node->DecRefCount();
    }
    void operator delete(void* storage)
    {
        MemoryManager::Instance().Deallocate(storage, false);
    }
};
}

// src: PC_PDB_2019 0x1403eae40
template void std::unique_ptr<QueuedNodeAttaches>::_Delete();

