// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include <new>

// @f4 0x140d19120
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSImpactManager_SoundHandlePool_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class BSSoundHandle {
public:
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BGSImpactManager {
public:
    class SoundHandlePool {
    public:
        struct HandleEntry {
            BSSoundHandle handle;
            uint64_t uiUnknown08; // meaning unknown
            float fUnknown10; // meaning unknown
        };
        SoundHandlePool(unsigned int auiPoolSize);
        BSTArray<HandleEntry, BSTArrayHeapAllocator> Entries;
    };
};

// src: PC_PDB_2019 0x140d19120
BGSImpactManager::SoundHandlePool::SoundHandlePool(unsigned int auiPoolSize)
{
    Entries.InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&Entries), auiPoolSize, sizeof(HandleEntry));
    AutoMemContext context(static_cast<MEM_CONTEXT>(47), false, 0, 0);

    for (unsigned int i = 0; i < auiPoolSize; ++i) {
        HandleEntry entry;
        entry.handle.iSoundID = ~0u;
        entry.handle.bAssumeSuccess = false;
        entry.handle.eState = 0;
        entry.uiUnknown08 = 0;
        entry.fUnknown10 = FLT_MAX;
        unsigned int index = Entries.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&Entries), Entries.capacity, sizeof(entry));
        new (static_cast<HandleEntry*>(Entries.data) + index) HandleEntry(entry);
    }
}
}   // namespace ns_BGSImpactManager_SoundHandlePool_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
