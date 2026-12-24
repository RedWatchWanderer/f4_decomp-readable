// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1407c1640
namespace ns_BGSTerrainManager_dtor {
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    long refCount;
};

extern NiAVObject *BGSTerrainManager_spLODObjectRoot, *BGSTerrainManager_spLODLandRoot, *BGSTerrainManager_spLODRoot;
extern void* BSTSingletonSDMBase_pinstanceS_31;
extern void BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(void* self, NiAVObject* ap3D);
class BGSTerrainManager;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;
extern void BGSTerrainManager_UnloadAll(BGSTerrainManager* self, bool abUnloadStaticData, bool abShutdown);
extern void BGSTerrainManager_KillChildNodeBuffer(BGSTerrainManager* self);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);

class BGSTerrainNode {
public:
    ~BGSTerrainNode();
    static void operator delete(void* block) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(block, false);
    }
};

template<class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~BSTArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class TESWorldSpace;
class BGSTerrainManager {
    bool bMapMode;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    char terrainSettings[0x50];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned uiNextUpdateNode;
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    unsigned uiLockedTerrainLOD, uiLockedObjectLOD, uiTotalChildNodes;
    unsigned char *pChildNodeBufferStart, *pChildNodeBufferCurr, *pChildNodeBufferEnd;
    unsigned uiNodeCount, LoadedRectUpdateDelay;
    float InteriorAdjustedOffset[3];
    BSTArray<BGSTerrainNode*> FadeNodeA;
public:
    ~BGSTerrainManager();
};

// src: PC_PDB_2019 0x1407c1640
BGSTerrainManager::~BGSTerrainManager() {
    MemoryContext context(0x51);
    if (BSTSingletonSDMBase_pinstanceS_31) {
        if (BGSTerrainManager_spLODObjectRoot)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_31, BGSTerrainManager_spLODObjectRoot);
        if (BGSTerrainManager_spLODLandRoot)
            BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject(BSTSingletonSDMBase_pinstanceS_31, BGSTerrainManager_spLODLandRoot);
    }
    BGSTerrainManager_UnloadAll(this, true, true);
    BGSTerrainManager_pActiveManager = this == BGSTerrainManager_pActiveManager ? 0 : BGSTerrainManager_pActiveManager;
    unsigned char* root = reinterpret_cast<unsigned char*>(pRootNode);
    if (root < pChildNodeBufferStart || root >= pChildNodeBufferEnd)
        delete pRootNode;
    BGSTerrainManager_KillChildNodeBuffer(this);
    NiAVObject* old = BGSTerrainManager_spLODRoot;
    if (old) {
        BGSTerrainManager_spLODRoot = 0;
        unsigned remaining = _InterlockedDecrement(&old->refCount);
        if (remaining == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BGSTerrainManager_dtor

// @f4 0x1407c2390
namespace ns_BGSTerrainManager_UpdateNodeFade {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSTerrainNode: its fade flags at 0x40)
class BGSTerrainNode
{
public:
    void UpdateFade();

    // Whether any fade (in, out or a pending one) still runs.
    bool IsFading() const { return (uiFlags & 0x38000) != 0; }

    char cData00[0x40];
    unsigned int uiFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSTerrainManager: the fading nodes at 0xe8)
class BGSTerrainManager
{
public:
    void UpdateNodeFade();

    char cData00[0xe8];
    BSTArray<BGSTerrainNode*> FadingNodes;   // 0xe8
};

// Advances the fade of every fading node and drops the nodes whose fade has ended.
// src: PC_PDB_2019 0x1407c2390
void BGSTerrainManager::UpdateNodeFade()
{
    FadingNodes.ConditionalRemove([](BGSTerrainNode* apNode, bool& rbRemove) -> BSContainer::ForEachResult
    {
        apNode->UpdateFade();
        rbRemove = !apNode->IsFading();
        return BSContainer::Continue;
    }, true);
}
}   // namespace ns_BGSTerrainManager_UpdateNodeFade

// @f4 0x1407c2490
namespace ns_BGSTerrainManager_UnloadAll {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};


class NiTexture;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer(T *pObject) throw() : m_pObject(pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    bool operator!=(const NiPointer &ptr) const { return m_pObject != ptr.m_pObject; }
};

template <class T> class NiTNewInterface {};

template <class T, class TAlloc> class NiTArray {
public:
    virtual ~NiTArray();
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void Compact() throw();
    void UpdateSize() {
        while (m_usSize > 0) {
            if (m_pBase[m_usSize - 1] != T(0))
                break;
            m_usSize--;
        }
    }
};

class NiNode {
public:
    char pad0[0x120];
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;

    void DetachAllChildren() throw();
    void CompactChildArray() {
        m_kChildren.Compact();
        m_kChildren.UpdateSize();
    }
};

class BGSTerrainNode {
public:
    enum CONTENT_TYPE {};
    void UnloadDataRecurse(CONTENT_TYPE aeDataToUnload) throw();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abShutdown) throw();
};

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData() throw();
};

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer &QInstance() throw();
    void SetTextures(NiTexture *apDiffuse, NiTexture *apNormal, NiTexture *apSpecular) throw();
};

struct ElementArray;
void ReleaseAll(ElementArray *apArray) throw();
extern ElementArray *BGSTerrainManager_pUpdateManager;

template <unsigned int SIZE> struct LODBlock {
    char data[SIZE];
};
template <class TBlock> struct LODBlockCache {
    virtual void Unk00() throw();
    virtual void Reset() throw();
    char pad08[0xf8];
    TBlock aBlocks[128];
    char kBlockPool[8];
};
typedef LODBlock<0x26c> LODBlockA;
typedef LODBlock<0x28c> LODBlockB;
typedef LODBlock<0x44c> LODBlockC;
extern LODBlockCache<LODBlockA> *BSTSingletonSDMBase_pinstanceS_96;
extern LODBlockCache<LODBlockB> *BSTSingletonSDMBase_pinstanceS_94;
extern LODBlockCache<LODBlockC> *BSTSingletonSDMBase_pinstanceS_95;
extern void BSResource_EntryBucketQueue_Process_lambda_bfe0b102(void *self, LODBlockA **appBlock) throw();
extern void BSResource_EntryBucketQueue_Process_lambda_ea97aef0(void *self, LODBlockB **appBlock) throw();
extern void BSResource_EntryBucketQueue_Process_lambda_bfd1e5af(void *self, LODBlockC **appBlock) throw();
extern NiNode *BGSTerrainManager_spTreeNode;

class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace *pWorld;
    BGSTerrainNode *pRootNode;
    char pad18[0x3d - 0x18];
    bool bHasLOD;
    char pad3e[0x60 - 0x3e];
    bool bStaticDataLoaded;

    void UnloadAll(bool abUnloadStaticData, bool abShutdown);
};

// src: PC_PDB_2019 0x1407c2490
void BGSTerrainManager::UnloadAll(bool abUnloadStaticData, bool abShutdown) {
    MemoryContext context(0x51);
    if (!bHasLOD)
        return;
    BGSTerrainNode::CONTENT_TYPE eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x7f;
    if (!abShutdown)
        eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x6f;
    if (pRootNode)
        pRootNode->UnloadDataRecurse(eDataToUnload);
    ReleaseAll(BGSTerrainManager_pUpdateManager);
    BSTSingletonSDMBase_pinstanceS_96->Reset();
    BSTSingletonSDMBase_pinstanceS_94->Reset();
    BSTSingletonSDMBase_pinstanceS_95->Reset();
    {
        LODBlockA *pBlock = BSTSingletonSDMBase_pinstanceS_96->aBlocks;
        LODBlockA *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_lambda_bfe0b102(pEnd, &pBlock);
    }
    {
        LODBlockB *pBlock = BSTSingletonSDMBase_pinstanceS_94->aBlocks;
        LODBlockB *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_lambda_ea97aef0(pEnd, &pBlock);
    }
    {
        LODBlockC *pBlock = BSTSingletonSDMBase_pinstanceS_95->aBlocks;
        LODBlockC *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_lambda_bfd1e5af(pEnd, &pBlock);
    }
    if (abUnloadStaticData) {
        BGSTerrainChunk::DeallocateStaticData(false);
        BGSDistantTreeBlock::DeallocateStaticData();
        bStaticDataLoaded = false;
    }
    if (BGSTerrainManager_spTreeNode) {
        BGSTerrainManager_spTreeNode->DetachAllChildren();
        BGSTerrainManager_spTreeNode->CompactChildArray();
    }
    if (abShutdown)
        BSDistantObjectInstanceRenderer::QInstance().SetTextures(0, 0, 0);
}
}   // namespace ns_BGSTerrainManager_UnloadAll

// @f4 0x142a675c0
namespace ns_init_bShowLODInEditor {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace ns_init_bShowLODInEditor

// @f4 0x142a67620
namespace ns_init_bUseNewTerrainSystem {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace ns_init_bUseNewTerrainSystem

// @f4 0x142bbedd0
namespace ns_atexit_bShowLODInEditor {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace ns_atexit_bShowLODInEditor

// @f4 0x142bbee10
namespace ns_atexit_bUseNewTerrainSystem {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace ns_atexit_bUseNewTerrainSystem

// @f4 0x142bbee50
namespace ns_atexit_fCameraAboveMaxHeightThreshold {
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
}   // namespace ns_atexit_fCameraAboveMaxHeightThreshold
