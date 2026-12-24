// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "BSFixedString.h"

// @f4 0x1416f3890
namespace ns_BSBehaviorGraphSwapSingleton_InitializeSubGraph {
enum IO_TASK_PRIORITY;
class BSFixedString;
struct SubgraphHandle { void* ulHandle; };
struct BSTObjectArenaScrapAlloc;

template <class T, class A, unsigned int N> class BSTObjectArena;

class BSSubBehaviorGraphSingleton
{
public:
    bool LoadSubGraph(BSFixedString const& filename,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& path,
                      BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& additional,
                      IO_TASK_PRIORITY const& priority, SubgraphHandle& handle);
    void RemoveSubGraph(SubgraphHandle const& handle);
};

struct BehaviorGraphSwapData
{
    void* object;
    uint8_t pad08[0x38];
    uint8_t useCount;
    uint8_t removeFlag;
    uint8_t pad42[6];
};

struct BehaviorGraphSwapDataArray
{
    BehaviorGraphSwapData* entries;
    BehaviorGraphSwapData& At(uint32_t i) { return entries[i]; }
    uint8_t pad08[8];
    uint32_t count;
    uint8_t pad14[4];
    uint8_t listData[0x10];
    BSSpinLock* lock;
};

class BShkbAnimationGraph
{
public:
    uint8_t pad00[0x3a0];
    BehaviorGraphSwapDataArray* swapData;
};

extern BSSubBehaviorGraphSingleton* BSTSingletonSDMBase_pinstanceS_328;

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle);
};

bool BehaviorGraphSwapDataIdentifierComparisonFunctor_BehaviorGraphSwapData_SubgraphHandle(BehaviorGraphSwapData* entry, SubgraphHandle const* handle);
int BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(BehaviorGraphSwapDataArray* array, void* object);
void RelinkGlobalTransitions_BSBehaviorGraphSwapSingleton(BShkbAnimationGraph* animation, BehaviorGraphSwapDataArray* array, void* field);

static inline uint32_t FindEntry(BehaviorGraphSwapDataArray* array, uint32_t count, SubgraphHandle const& arHandle)
{
    uint32_t index = 0xffffffffu;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (index != 0xffffffffu)
            break;
        BehaviorGraphSwapData* base = array->entries;
        if (BehaviorGraphSwapDataIdentifierComparisonFunctor_BehaviorGraphSwapData_SubgraphHandle(base + i, &arHandle))
            index = i;
    }
    return index;
}

// src: PC_PDB_2019 0x1416f3890
bool BSBehaviorGraphSwapSingleton::InitializeSubGraph(BShkbAnimationGraph& arAnimationGraphC, BSFixedString const& arGraphFilenameC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAnimationPathAC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> const& arAddtionalFileToRequestAC, IO_TASK_PRIORITY const& arePriorityC, SubgraphHandle& arHandle)
{
    BehaviorGraphSwapDataArray* array = arAnimationGraphC.swapData;
    bool result = false;
    bool relink = false;

    if (array)
    {
        if (BSTSingletonSDMBase_pinstanceS_328->LoadSubGraph(arGraphFilenameC, arAnimationPathAC, arAddtionalFileToRequestAC, arePriorityC, arHandle))
        {
            {
                BSAutoLock<BSSpinLock> guard(*array->lock);

                uint32_t count = array->count;
                uint32_t index = FindEntry(array, count, arHandle);

                if (index == 0xffffffffu)
                {
                    uint32_t j = 0;
                    if (count)
                    {
                        do
                        {
                            if (index != 0xffffffffu)
                                break;
                            BehaviorGraphSwapData* entry = &array->entries[j];
                            if (!(entry->useCount > 0) && entry->removeFlag == 0)
                            {
                                entry->object = arHandle.ulHandle;
                                index = j;
                            }
                            ++j;
                        } while (j < array->count);
                    }
                    if (index == 0xffffffffu)
                        index = BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_Add_SubgraphHandle(array, arHandle.ulHandle);
                }

                if (index < array->count)
                {
                    ++array->entries[index].useCount;
                    if (array->entries[index].removeFlag != 0)
                    {
                        BSTSingletonSDMBase_pinstanceS_328->RemoveSubGraph(arHandle);
                        array->entries[index].removeFlag = 0;
                        relink = true;
                    }
                    result = true;
                }
            }

            if (relink)
            {
                BSAutoLock<BSSpinLock> guard(*array->lock);
                RelinkGlobalTransitions_BSBehaviorGraphSwapSingleton(&arAnimationGraphC, array, &array->listData);
            }
        }
    }
    return result;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_InitializeSubGraph

// @f4 0x1416f7010
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTTuple_hkbBehaviorGraph_SymbolMapCollection {
class hkbBehaviorGraph;

class SymbolMapCollection {   // `anonymous namespace'::SymbolMapCollection
public:
    SymbolMapCollection(const SymbolMapCollection& arOther) { SymbolMapCollection_ctor_SymbolMapCollection(arOther); }
    void SymbolMapCollection_ctor_SymbolMapCollection(const SymbolMapCollection& arOther);   // SymbolMapCollection copy constructor
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};
typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> GraphSymbols;

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    enum { kLocal = 0x80000000 };
    void* GetBuffer() { return (uiCapacity & kLocal) ? static_cast<void*>(&kData) : kData.pHeap; }
    uint32_t uiCapacity;   // 00
    uint32_t pad04;
    union {
        void* pHeap;
        char cLocal[N];
    } kData;               // 08
};

class GraphSymbolsArray : public BSTSmallArrayHeapAllocator<32> {
public:
    // BSTArray<GraphSymbols, BSTSmallArrayHeapAllocator<32>>::ConstructItems<const GraphSymbols&>
    void BSTArray_ConstructItems_u_int_u_int_BSTTuple_hkbBehaviorGraph_SymbolMapCollection(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0);
};

void GraphSymbolsArray::BSTArray_ConstructItems_u_int_u_int_BSTTuple_hkbBehaviorGraph_SymbolMapCollection(uint32_t aiStartIndex, uint32_t aiCount, const GraphSymbols& aP0) {
    GraphSymbols* pItem = static_cast<GraphSymbols*>(GetBuffer()) + aiStartIndex;
    if (aiCount) {
        size_t uiRemaining = aiCount;
        do {
            new (pItem) GraphSymbols(aP0);
            ++pItem;
        } while (--uiRemaining);
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSTTuple_hkbBehaviorGraph_SymbolMapCollection

// @f4 0x1416f72f0
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_9f609f42 {
class BShkbAnimationGraph;

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: PC_PDB_2019 (BSTSmartPointer: the pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArray<T, 1>: the high bit of the capacity word says the item is stored inline)
template <class T>
class BSTSmallArray
{
public:
    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const
    {
        const T* pData = (uiCapacityAndFlag & 0x80000000) ? reinterpret_cast<const T*>(&pHeapData) : pHeapData;
        return pData[auiIndex];
    }

    unsigned int uiCapacityAndFlag;    // 0x00
    T* pHeapData;                      // 0x08 (the inline item when local)
    unsigned int uiSize;               // 0x10
};

class BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>)
template <class T, class Allocator, unsigned int N>
class BSTObjectArena
{
public:
    void* Reserve();   // Reserve: room for one more item, or null

    void push_back(const T& arValue)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arValue);
    }
};

const BSFixedString& BShkbAnimationGraph_GetGraphTypeImpl(BShkbAnimationGraph* apGraph);   // a name of the graph
extern BSFixedString BShkbAnimationGraph_GraphTypeName;   // the name the lambda looks for

// src: PC_PDB_2019 (BSAnimationGraphManager, 224 bytes: its graphs at 0x40 and the update lock at 0xc8)
class BSAnimationGraphManager
{
public:
    template <class F>
    void ForEachAnimationGraph(const F& arFunctorC) const;

    char cData00[0x40];
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph> > spGraphA;   // 0x40
    char cData58[0xc8 - 0x58];
    mutable BSSpinLock slUpdateLock;                                  // 0xc8
};

// The lambda that collects the graphs whose name matches into an arena.
class lambda_9f609f42a18d705985ccca5b40baa3d7
{
public:
    void operator()(const BSTSmartPointer<BShkbAnimationGraph>& arspGraph) const
    {
        if (BShkbAnimationGraph_GetGraphTypeImpl(arspGraph.get()) == BShkbAnimationGraph_GraphTypeName)
            rGraphs.push_back(arspGraph.get());
    }

    BSTObjectArena<BShkbAnimationGraph*, BSTObjectArenaScrapAlloc, 32>& rGraphs;
};

// Calls the functor on each graph, with the update lock held.
// src: PC_PDB_2019 0x1416f72f0
template <class F>
void BSAnimationGraphManager::ForEachAnimationGraph(const F& arFunctorC) const
{
    ScopedMemoryContext kContext(0x73);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    for (unsigned int i = 0; i < spGraphA.size(); ++i)
    {
        const BSTSmartPointer<BShkbAnimationGraph>& rspGraph = spGraphA[i];
        if (rspGraph)
            arFunctorC(rspGraph);
    }
}

template void BSAnimationGraphManager::ForEachAnimationGraph<lambda_9f609f42a18d705985ccca5b40baa3d7>(
    const lambda_9f609f42a18d705985ccca5b40baa3d7& arFunctorC) const;
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_9f609f42
