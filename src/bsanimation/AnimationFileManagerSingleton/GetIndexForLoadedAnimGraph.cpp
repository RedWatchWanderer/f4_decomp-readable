#include "f4_common.h"
#include "BSTArray.h"

// src: PC_PDB_2019 0x1416a76a0
// `anonymous namespace'::GetIndexForLoadedAnimGraph (BSAnimation/AnimationFileManagerSingleton.cpp): under the
// loaded-idle read lock, finds the loaded idle entry of the animation graph (and file, when given) that is still free.

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    const char* pData;   // 00 (BSStringPool::Entry*)
};

bool operator==(const BSFixedString& arString, const char* apString);

// src: PC_PDB_2019 (BSReadWriteLock, reduced)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;           // 00
    volatile uint32_t uiLockCount;     // 04
};

// src: PC_PDB_2019 (LoadedIdleAnimData, reduced to what this search reads)
struct LoadedIdleAnimData
{
    BSFixedString strFilename;       // 00
    void* pAnimationData;            // 08
    void* pBindingData;              // 10
    uint64_t uiLoadedHandle;         // 18
    uint64_t uiAnimationGraph;       // 20
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

extern BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA;   // LoadedHandleAndBindingA (src: PC_PDB_2019 data name)
extern BSReadWriteLock LoadedIdleLock;                // LoadedIdleLock (src: PC_PDB_2019 data name)

namespace
{
    unsigned int GetIndexForLoadedAnimGraph(unsigned __int64 auiAnimationGraph, const char* apFilename)
    {
        LoadedIdleLock.LockForRead();
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; uiIndex == 0xFFFFFFFF && i < LoadedHandleAndBindingA.GetSize(); ++i) {
            if (LoadedHandleAndBindingA[i].uiAnimationGraph == auiAnimationGraph
                && (!apFilename || LoadedHandleAndBindingA[i].strFilename == apFilename)
                && LoadedHandleAndBindingA[i].uiLoadedHandle == 0xFFFFFFFF) {
                uiIndex = i;
            }
        }
        LoadedIdleLock.UnlockRead();
        return uiIndex;
    }
}
