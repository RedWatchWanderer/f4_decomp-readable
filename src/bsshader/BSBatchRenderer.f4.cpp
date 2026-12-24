// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"

// @f4 0x14287e860
namespace ns_BSBatchRenderer_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
extern void BSTSmallIndexScatterTableUtil_DeleteTable(void*) throw();
extern __declspec(thread) unsigned etMemContextS_2;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS_2) { etMemContextS_2 = 30; }
    ~RenderHeapScope() { etMemContextS_2 = previous; }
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
    BSBatchRenderer *renderer;
    BSRenderPass *head, *tail;
    float depth;
    unsigned count;
    unsigned char flags, group;
    ~GeometryGroup() throw();
    static void operator delete(void *p) { FreeRenderMemory(p); }
    static void operator delete[](void *p) { FreeRenderMemory(p); }
};
struct PassRange { unsigned first, last; };
class BSBatchRenderer {
public:
    virtual ~BSBatchRenderer() throw();
    PassArray<PassGroup> passes[13];
    PassMap indices[13];
    PassRange ranges[13];
    unsigned currentFirstPass, currentLastPass;
    bool autoClear;
    GeometryGroup *groups[23], *alphaGroup;
    unsigned alphaCount;
    GeometryGroup *alphaGroups;
    PassArray<CommandBufferEntry> pending;
    PassMap pendingIndex;
    CommandBufferEntry *current, *head, **tail;
    unsigned frame;
};
inline GeometryGroup::~GeometryGroup() throw() {
    if (renderer) {
        delete renderer;
        renderer = 0;
    }
}
// src: RTTI and the geometry group and pass-array layout.
BSBatchRenderer::~BSBatchRenderer() throw() {
    RenderHeapScope heap;
    {
        RenderHeapScope clearHeap;
        for (unsigned index = 0; index < 13; ++index) {
            for (PassGroup &entry : passes[index])
                entry.passHead = 0;
            ranges[index].last = 0xffff;
            ranges[index].first = 0xffff;
        }
    }
    for (unsigned i = 0; i < 23; ++i)
        delete groups[i];
    delete alphaGroup;
    delete[] alphaGroups;
    for (CommandBufferEntry &entry : pending) {
        if (entry.data)
            FreeRenderMemory(entry.data);
    }
}
}   // namespace ns_BSBatchRenderer_dtor

// @f4 0x14287fc70
namespace ns_BSBatchRenderer_RenderPassImmediately_Standard {
// src: PC_PDB_2019 0x14287fc70

class NiAlphaProperty;
class BSShaderProperty;
class BSRenderPass;

class BSShader
{
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void preDraw(BSRenderPass* pass) = 0;
    virtual void postDraw(BSRenderPass* pass) = 0;

    void SetupGeometryAlphaBlending(NiAlphaProperty const* alpha, BSShaderProperty* prop);
};

class BSRenderPass
{
public:
    void* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;

    NiAlphaProperty* GetAlphaProperty() const;
};

class BSBatchRenderer
{
public:
    static void Draw(BSRenderPass* pass);
    static void RenderPassImmediately_Standard(BSRenderPass* pass, bool alphaPass);
};

extern "C" void* BSSkyShader_pInstance;
extern "C" __declspec(thread) unsigned int etMemContextS_2;


struct TlsGuard {
    unsigned int saved;
    TlsGuard() { saved = etMemContextS_2; etMemContextS_2 = 0x18; }
    ~TlsGuard() { etMemContextS_2 = saved; }
};

void BSBatchRenderer::RenderPassImmediately_Standard(BSRenderPass* apRenderPass, bool abAlphaPass)
{
    TlsGuard guard;
    BSShader* pShader = apRenderPass->pShader;
    if (pShader != BSSkyShader_pInstance && abAlphaPass)
    {
        NiAlphaProperty* alpha = apRenderPass->GetAlphaProperty();
        pShader->SetupGeometryAlphaBlending(alpha, apRenderPass->pShaderProperty);
    }
    pShader->preDraw(apRenderPass);
    Draw(apRenderPass);
    pShader->postDraw(apRenderPass);
}
}   // namespace ns_BSBatchRenderer_RenderPassImmediately_Standard

// @f4 0x1428805c0
namespace ns_BSBatchRenderer_GeometryGroup_RegisterPass {
// src: PC_PDB_2019 0x1428805c0

extern "C" __declspec(thread) int etMemContextS_2;
extern "C" char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern "C" unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);   // MemoryManager::UpdateInitState

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~MemoryContextScope() { etMemContextS_2 = iOld; }
    int iOld;
};

class BSRenderPass
{
public:
    char pad00[0x40];
    BSRenderPass* pPassGroupNext;   // +0x40
};

class BSBatchRenderer
{
public:
    enum GEOMETRY_GROUP_ENUM
    {
        GEOMETRY_GROUP_NONE = -1
    };

    explicit BSBatchRenderer(unsigned int auiInitialSize);
    void RegisterPassGeometryGroup(BSRenderPass* apPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAppendPass);

    void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    void operator delete(void* apMem);

    class GeometryGroup;

    char pad000[0x350];
    bool bAutoClearPasses;   // +0x350
    char pad351[0x480 - 0x351];
};

struct PersistentPassList
{
    void Add(BSRenderPass* apPass)
    {
        if (!pHead) {
            pHead = apPass;
            pTail = apPass;
        }
        else {
            pTail->pPassGroupNext = apPass;
            pTail = apPass;
        }
        apPass->pPassGroupNext = 0;
    }
    void AddHead(BSRenderPass* apPass)
    {
        BSRenderPass* pOldHead = pHead;
        if (!pOldHead)
            pTail = apPass;
        apPass->pPassGroupNext = pOldHead;
        pHead = apPass;
    }

    BSRenderPass* pHead;
    BSRenderPass* pTail;
};

class BSBatchRenderer::GeometryGroup
{
public:
    void RegisterPass(BSRenderPass* apRenderPass, bool abAddToFront, bool abAutoClearPasses);

    BSBatchRenderer* pBatchRenderer;   // +0x00
    PersistentPassList PassList;       // +0x08
    float fDepth;                      // +0x18
    unsigned int uiCount;              // +0x1c
    unsigned char ucFlags;             // +0x20
    unsigned char ucGroup;             // +0x21
};

void BSBatchRenderer::GeometryGroup::RegisterPass(BSRenderPass* apRenderPass, bool abAddToFront, bool abAutoClearPasses)
{
    MemoryContextScope kScope(0x1e);
    if ((ucFlags & 1) > 0) {
        if (abAddToFront)
            PassList.AddHead(apRenderPass);
        else
            PassList.Add(apRenderPass);
    }
    else {
        if (!pBatchRenderer)
            pBatchRenderer = new BSBatchRenderer(100);
        pBatchRenderer->bAutoClearPasses = abAutoClearPasses;
        pBatchRenderer->RegisterPassGeometryGroup(apRenderPass, GEOMETRY_GROUP_NONE, false);
    }
    ++uiCount;
}
}   // namespace ns_BSBatchRenderer_GeometryGroup_RegisterPass

// @f4 0x142881150
namespace ns_BSBatchRenderer_StartGroupingAlphas {
extern void BSBatchRenderer_GeometryGroup_ClearPasses(void* self, int aiShader);

extern __declspec(thread) unsigned etMemContextS_2;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) void* BSBatchRenderer_pCurrentAlphaGroup;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS_2) { etMemContextS_2 = 30; }
    ~RenderHeapScope() { etMemContextS_2 = previous; }
};

class NiBound {
public:
    NiPoint3 kCenter;
    float fRadius;
};

class NiCamera {
public:
    char cameraData[0x70];
    NiPoint3 kWorldDirection;
};

static __forceinline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

class BSBatchRenderer {
public:
    struct GeometryGroup {
        void* pRenderer;
        void* pHead;
        void* pTail;
        float fDepth;
        unsigned int uiPassCount;
        unsigned char ucFlags;
        unsigned char ucGroup;
        unsigned char ucPad[6];

        void ClearPasses(int aiShader) { BSBatchRenderer_GeometryGroup_ClearPasses(this, aiShader); }
    };

    void StartGroupingAlphas(const NiBound& aBound, bool abZPrePass, const NiCamera* apCamera, bool abGetSortByClosestPoint);

    char renderData[0x418];
    unsigned int uiGroupingAlphasGroupCount;
    char pad41C[4];
    GeometryGroup* pGroupingAlphasGroup;
};

// src: PC_PDB_2019 0x142881150
void BSBatchRenderer::StartGroupingAlphas(const NiBound& aBound, bool abZPrePass, const NiCamera* apCamera, bool abGetSortByClosestPoint)
{
    RenderHeapScope heap;
    if (BSBatchRenderer_iGroupingAlphas == 0 && apCamera) {
        unsigned int uiCount = uiGroupingAlphasGroupCount;
        if (uiCount < 0x1ff) {
            unsigned int uiNext = uiCount + 1;
            uiGroupingAlphasGroupCount = uiNext;
            uiCount = uiNext < 0x1ff ? uiNext : 0x1ff;
        }
        GeometryGroup* pGroup = &pGroupingAlphasGroup[uiCount - 1];
        pGroup->ClearPasses(13);
        unsigned int uiZ = abZPrePass;
        NiPoint3 kDir = apCamera->kWorldDirection;
        float fDepth = Dot(aBound.kCenter, kDir);
        pGroup->fDepth = abGetSortByClosestPoint ? fDepth - aBound.fRadius : fDepth;
        if (!uiZ)
            pGroup->ucFlags |= 1;
        else
            pGroup->ucFlags &= 0xfe;
        BSBatchRenderer_pCurrentAlphaGroup = pGroup;
        BSBatchRenderer_bAlphaGroupZPrePass = abZPrePass;
    }
    if (apCamera)
        ++BSBatchRenderer_iGroupingAlphas;
}
}   // namespace ns_BSBatchRenderer_StartGroupingAlphas

// @f4 0x142881290
namespace ns_BSBatchRenderer_StopGroupingAlphas {
// Thread-local state: the current memory context, and the alpha grouping state of the batch renderer.
extern __declspec(thread) int etMemContextS_2;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;

class BSBatchRenderer {
public:
    class GeometryGroup;

    virtual ~BSBatchRenderer();
    void StopGroupingAlphas();

    uint8_t renderPassData[0x408];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
};

extern __declspec(thread) BSBatchRenderer::GeometryGroup* BSBatchRenderer_pCurrentAlphaGroup;

namespace BSMTAManager {
bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* group);
}

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextTracker() { etMemContextS_2 = savedContext; }

    int savedContext;
};

// Ends a run of grouped alpha geometry on this thread.  src: PC_PDB_2019 0x142881290
void BSBatchRenderer::StopGroupingAlphas()
{
    MemoryContextTracker tracker(0x1e);
    if (BSBatchRenderer_iGroupingAlphas == 1) {
        if (!BSMTAManager::GetHasAlphaGroup(BSBatchRenderer_pCurrentAlphaGroup))
            --uiGroupingAlphasGroupCount;
        BSBatchRenderer_pCurrentAlphaGroup = 0;
        BSBatchRenderer_bAlphaGroupZPrePass = false;
    }
    int count = BSBatchRenderer_iGroupingAlphas - 1;
    BSBatchRenderer_iGroupingAlphas = count < 0 ? 0 : count;
}
}   // namespace ns_BSBatchRenderer_StopGroupingAlphas
