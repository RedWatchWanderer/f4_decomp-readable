// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14287e860  bsshader/BSBatchRenderer.cpp:249
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTSmallIndexScatterTableUtil_DeleteTable(void*) throw();
extern __declspec(thread) unsigned etMemContextS;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS) { etMemContextS = 30; }
    ~RenderHeapScope() { etMemContextS = previous; }
};
inline void FreeRenderMemory(void *memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}
struct BSRenderPass;
struct PassGroup {
    BSRenderPass *passHead;
    unsigned passEnum;
    unsigned short nextPassGroup, commandBufferPasses;
};
struct CommandBufferEntry { void *data; unsigned __int64 groupAndPass; };
template<class T> struct PassIterator {
         T *ptr;
         PassIterator(T *p): ptr(p) {}

         T &operator*() const {return *ptr;}
         PassIterator &operator++(){++ptr; return *this;}
         bool operator!=(const PassIterator &other) const {return ptr!=other.ptr;}
     };
template<class T> struct PassArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool empty() const { return count.size == 0; }
    PassIterator<T> begin() const { return empty() ? 0 : static_cast<T*>(storage.data); }
    PassIterator<T> end() const { return empty() ? 0 : static_cast<T*>(storage.data) + count.size; }
    ~PassArray() throw() {
        if (storage.data) {
            storage.Deallocate();
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};
struct PassMap {
    void *allocator, *entries;
    unsigned capacity, mask, freeCount, freeIndex;
    ~PassMap() throw() { BSTSmallIndexScatterTableUtil_DeleteTable(entries); }
};
class BSBatchRenderer;
struct GeometryGroup {
    BSBatchRenderer *pBatchRenderer;
    BSRenderPass *PassList_pHead, *PassList_pTail;
    float fDepth;
    unsigned uiCount;
    unsigned char ucFlags, ucGroup;
    ~GeometryGroup() throw();
    static void operator delete(void *p) { FreeRenderMemory(p); }
    static void operator delete[](void *p) { FreeRenderMemory(p); }
};
struct PassRange { unsigned first, last; };
class BSBatchRenderer {
public:
    virtual ~BSBatchRenderer() throw();
    PassArray<PassGroup> RenderPassA[13];
    PassMap RenderPassMap[13];
    PassRange kActivePassIndexListA[13];
    unsigned uiCurrentFirstPass, uiCurrentLastPass;
    bool bAutoClearPasses;
    GeometryGroup *pGeometryGroupsA[23], *pAlphaGroup;
    unsigned uiGroupingAlphasGroupCount;
    GeometryGroup *pGroupingAlphasGroup;
    PassArray<CommandBufferEntry> CommandBufferPassesA;
    PassMap CommandBufferPasses;
    CommandBufferEntry *pBufferPassesCurr, *pBufferPassesHead, **ppBufferPassesTail;
    unsigned BufferPassesCurrAllocFrame;
};
inline GeometryGroup::~GeometryGroup() throw() {
    if (pBatchRenderer) {
        delete pBatchRenderer;
        pBatchRenderer = 0;
    }
}
// src: RTTI and the geometry group and pass-array layout.
BSBatchRenderer::~BSBatchRenderer() throw() {
    RenderHeapScope heap;
    {
        RenderHeapScope clearHeap;
        for (unsigned index = 0; index < 13; ++index) {
            for (PassGroup &entry : RenderPassA[index])
                entry.passHead = 0;
            kActivePassIndexListA[index].last = 0xffff;
            kActivePassIndexListA[index].first = 0xffff;
        }
    }
    for (unsigned i = 0; i < 23; ++i)
        delete pGeometryGroupsA[i];
    delete pAlphaGroup;
#ifdef __clang__
    // The game's MSVC 2012 new[] stores a 32-bit count in an 8-byte
    // cookie. Clang's delete[] also reads the uninitialized high word.
    if (pGroupingAlphasGroup) {
        static_assert(sizeof(GeometryGroup) == 0x28, "geometry group stride");
        char* cookie = reinterpret_cast<char*>(pGroupingAlphasGroup) - 8;
        unsigned count;
        __builtin_memcpy(&count, cookie, sizeof(count));
        while (count)
            pGroupingAlphasGroup[--count].~GeometryGroup();
        GeometryGroup::operator delete[](cookie);
    }
#else
    delete[] pGroupingAlphasGroup;
#endif
    for (CommandBufferEntry &entry : CommandBufferPassesA) {
        if (entry.data)
            FreeRenderMemory(entry.data);
    }
}
