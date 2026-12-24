// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x142850100
namespace ns_DrawWorld_Restore1stPersonToWorld {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& kOther)
    {
        x = kOther.x;
        y = kOther.y;
        z = kOther.z;
        return *this;
    }

    float x, y, z;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_lRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    volatile long m_lRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    char pad10[0x60 - 0x10];
    NiPoint3 m_kLocalTranslate;  // 60
    char pad6c[0xa0 - 0x6c];
    NiPoint3 m_kWorldTranslate;  // A0
    char padac[0x108 - 0xac];
    unsigned __int64 m_uFlags;   // 108
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    BSTArrayIterator(T* p) : m_p(p) {}
    T& operator*() const { return *m_p; }
    BSTArrayIterator& operator++() { ++m_p; return *this; }
    bool operator!=(const BSTArrayIterator& kOther) const { return m_p != kOther.m_p; }

    T* m_p;
};

// A BSTArray of scene objects kept by DrawWorld.
struct ObjectArray {
    typedef BSTArrayIterator<NiPointer<NiAVObject> > iterator;

    iterator begin()
    {
        NiPointer<NiAVObject>* first = static_cast<NiPointer<NiAVObject>*>(alloc.data);
        if (!base.size)
            first = 0;
        return iterator(first);
    }

    iterator end()
    {
        NiPointer<NiAVObject>* last = 0;
        if (base.size)
            last = static_cast<NiPointer<NiAVObject>*>(alloc.data) + base.size;
        return iterator(last);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

enum BSVisitControl {
    BSVC_CONTINUE = 0
};

class BSGeometry;

// BSVisit::TraverseScenegraphGeometries<lambda>
template <class F>
struct BSVisit_TraverseScenegraphGeometries_lambda_a13b353f_ {
    static BSVisitControl Call(NiAVObject* apAVObject, const F& visitor);
};

template <class F>
inline BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const F& visitor)
{
    return BSVisit_TraverseScenegraphGeometries_lambda_a13b353f_<F>::Call(apAVObject, visitor);
}

class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int uiStage);
};

class BSShaderManager {
public:
    static void SetRenderMode(unsigned int uiMode);
};

struct EyeHolder {
    char pad00[0x28];
    NiAVObject* pEyeObject;  // 28
};

struct AccumulatorState {
    char pad000[0x30c];
    NiPoint3 kEyePosition;  // 30C
};

extern ObjectArray DrawWorld_Additional1stPersonGeom;          // first-person objects moved into the world
extern NiPoint3 DrawWorld_k1stPersonCameraLocation;             // saved camera position
extern NiAVObject* DrawWorld_sp1stPersonCamera;          // the camera
extern unsigned int DrawWorld_ui1stPersonThreadStage;         // saved thread stage
extern EyeHolder* DrawWorld_pCamera;
extern AccumulatorState* DrawWorld_pShadowSceneNode;

namespace DrawWorld {
    void Restore1stPersonToWorld();
}

// src: PC_PDB_2019 0x142850100
void DrawWorld::Restore1stPersonToWorld()
{
    for (NiPointer<NiAVObject>& spObject : DrawWorld_Additional1stPersonGeom) {
        spObject->m_uFlags &= ~0x800ull;
        TraverseScenegraphGeometries(spObject, [](BSGeometry*) -> BSVisitControl { return BSVC_CONTINUE; });
    }

    if (DrawWorld_Additional1stPersonGeom.alloc.data) {
        NiPointer<NiAVObject>* pItem = static_cast<NiPointer<NiAVObject>*>(DrawWorld_Additional1stPersonGeom.alloc.data);
        uint32_t uiCount = DrawWorld_Additional1stPersonGeom.base.size;
        if (uiCount) {
            for (size_t i = uiCount; i; --i) {
                pItem->~NiPointer<NiAVObject>();
                ++pItem;
            }
        }
        DrawWorld_Additional1stPersonGeom.alloc.Deallocate();
        DrawWorld_Additional1stPersonGeom.base.size = 0;
    }

    DrawWorld_sp1stPersonCamera->m_kWorldTranslate = DrawWorld_k1stPersonCameraLocation;
    BSThreadStagesManager::SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    DrawWorld_pShadowSceneNode->kEyePosition = DrawWorld_pCamera->pEyeObject->m_kLocalTranslate;
    BSShaderManager::SetRenderMode(0);
}
}   // namespace ns_DrawWorld_Restore1stPersonToWorld

// @f4 0x142857110
namespace ns_DrawWorld_Imagespace {
enum MEM_CONTEXT { kImageSpaceMemoryContext = 0x1f };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };

class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetUseDynamicResolutionViewportAsDefaultViewport(bool enabled);
};
}

template <class T>
class NiRect
{
public:
    T left, right, top, bottom;
};

class NiCamera
{
public:
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    void SetViewPort(const NiRect<float>& port) { m_kPort = port; }

private:
    unsigned char stateBeforeViewPort[0x184];
    NiRect<float> m_kPort;
};

class NiAccumulator {};
class NiBackToFrontAccumulator : public NiAccumulator {};
class NiAlphaAccumulator : public NiBackToFrontAccumulator {};
class BSShaderAccumulator : public NiAlphaAccumulator {};
class NiAVObject;

class BSCullingProcess
{
public:
    enum CullMode { kNormal, kAllPass };

    void SetCamera(const NiCamera* camera) { m_pkCamera = camera; }
    void SetCullMode(CullMode mode) { m_cullMode = mode; }
    void SetAccumulator(NiAccumulator* accumulator);

private:
    unsigned char stateBeforeCamera[0x18];
    const NiCamera* m_pkCamera;
    unsigned char stateBeforeCullMode[0x138];
    CullMode m_cullMode;
};

class ImageSpaceManager
{
public:
    void RenderEffectRange(int first, int last, int sourceTarget, int destinationTarget);
    static void Gamma(int sourceTarget, int destinationTarget, bool useDynamicResolution);
};

class BSBloodSplatterShader
{
public:
    static void ComputeScreenSpaceLightLoc(NiCamera* camera);
};

class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera*, NiAVObject*, BSCullingProcess&, bool);
    static void RenderScene(NiCamera*, BSShaderAccumulator*, bool);
};

extern "C" {
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool ImageSpaceManager_bEOFEnabled;
extern NiCamera* DrawWorld_pCamera;
extern const NiCamera* BSShaderManager_spCamera;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern void (*DrawWorld_CompanionLocalMapRenderFn)();
extern void (*DrawWorld_Interface3DRenderFn)(int);
extern int DrawWorld_iDestination;
extern void (*DrawWorld_Interface3DPostAARenderFn)(int);
extern bool DrawWorld_bScreenSplatter;
extern BSCullingProcess* DrawWorld_pCullingProcess;
extern NiCamera* DrawWorld_pScreenSplatterCamera;
extern NiAVObject* DrawWorld_pScreenSplatterRoot;
extern BSShaderAccumulator* DrawWorld_spScreenSplatterAccum;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x142857110
void Imagespace()
{
    AutoMemContext memoryContext(kImageSpaceMemoryContext);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::kRestoreTarget, 0, false);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    const NiRect<float> viewport = DrawWorld_pCamera->GetViewPort();

    if (ImageSpaceManager_bEOFEnabled) {
        ImageSpaceManager_pInstance->RenderEffectRange(0, 13, 1, 1);
        DrawWorld_CompanionLocalMapRenderFn();
        DrawWorld_Interface3DRenderFn(1);
        ImageSpaceManager_pInstance->RenderEffectRange(15, 21, 1, DrawWorld_iDestination);
        BSGraphics_gRenderTargetManager.SetUseDynamicResolutionViewportAsDefaultViewport(false);
        DrawWorld_Interface3DPostAARenderFn(DrawWorld_iDestination);
    } else {
        DrawWorld_Interface3DRenderFn(1);
        ImageSpaceManager::Gamma(1, DrawWorld_iDestination, false);
    }
    DrawWorld_pCamera->SetViewPort(viewport);

    if (DrawWorld_bScreenSplatter) {
        BSCullingProcess* culling = DrawWorld_pCullingProcess;
        culling->SetCullMode(BSCullingProcess::kAllPass);
        BSBloodSplatterShader::ComputeScreenSpaceLightLoc(DrawWorld_pCamera);
        culling->SetCamera(DrawWorld_pScreenSplatterCamera);
        culling->SetAccumulator(DrawWorld_spScreenSplatterAccum);
        BSShaderUtil::AccumulateScene(DrawWorld_pScreenSplatterCamera, DrawWorld_pScreenSplatterRoot, *culling, false);
        BSShaderUtil::RenderScene(DrawWorld_pScreenSplatterCamera, DrawWorld_spScreenSplatterAccum, false);
        culling->SetAccumulator(nullptr);
        culling->SetCullMode(BSCullingProcess::kNormal);
    }
}
}
}   // namespace ns_DrawWorld_Imagespace

// @f4 0x142858f20
namespace ns_BSCullingGroup_scalar_deleting_dtor {
// src: PC_PDB_2019 0x142858f20
// BSShader/DrawWorld.cpp: BSCullingGroup::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSCuller;
class BSCompoundFrustum;
class NiCamera;

namespace CullingJob
{
struct SubGroup;
}

namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x, y, z, w;
};
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* pFree;
    unsigned int uiSize;
    unsigned int uiCapacity;
    void* pPages;
    void* pAllocator;
    unsigned int uiPageCount;
};

class BSCullingGroup
{
public:
    struct CullerArenaAlloc;

    ~BSCullingGroup() { Cleanup(true, true); }

    void Cleanup(bool bClearArenas, bool bReleaseCullers);

    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

void* BSCullingGroup_scalar_deleting_dtor(BSCullingGroup* pGroup, unsigned int uiFlags)
{
    pGroup->~BSCullingGroup();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pGroup, true);
    return pGroup;
}
}   // namespace ns_BSCullingGroup_scalar_deleting_dtor

// @f4 0x142b4c020
namespace ns_init_bComputeShaderDeferredTiledLighting {
// src: PC_PDB_2019 0x142b4c020: bComputeShaderDeferredTiledLighting. One definition, two functions: its dynamic initializer 0x142b4c020 and its atexit
// destructor 0x142c09640.
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
}   // namespace ns_init_bComputeShaderDeferredTiledLighting

// @f4 0x142b4c080
namespace ns_init_bForceIgnoreSmoothness {
// src: PC_PDB_2019 0x142b4c080: bForceIgnoreSmoothness. One definition, two functions: its dynamic initializer 0x142b4c080 and its atexit
// destructor 0x142c09680.
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
}   // namespace ns_init_bForceIgnoreSmoothness

// @f4 0x142b4c0e0
namespace ns_init_bNVGodrays_ForceCasters {
// src: PC_PDB_2019 0x142b4c0e0: bNVGodrays_ForceCasters. One definition, two functions: its dynamic initializer 0x142b4c0e0 and its atexit
// destructor 0x142c096c0.
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
}   // namespace ns_init_bNVGodrays_ForceCasters

// @f4 0x142b4c140
namespace ns_init_bSinglePassDirShadow {
// src: PC_PDB_2019 0x142b4c140: bSinglePassDirShadow. One definition, two functions: its dynamic initializer 0x142b4c140 and its atexit
// destructor 0x142c09700.
SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
}   // namespace ns_init_bSinglePassDirShadow

// @f4 0x142b4c1a0
namespace ns_init_bUseAutoDynamicResolution {
// src: PC_PDB_2019 0x142b4c1a0: bUseAutoDynamicResolution. One definition, two functions: its dynamic initializer 0x142b4c1a0 and its atexit
// destructor 0x142c09740.
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
}   // namespace ns_init_bUseAutoDynamicResolution

// @f4 0x142b4c200
namespace ns_init_bZPrePass {
// src: PC_PDB_2019 0x142b4c200: bZPrePass. One definition, two functions: its dynamic initializer 0x142b4c200 and its atexit
// destructor 0x142c09780.
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
}   // namespace ns_init_bZPrePass

// @f4 0x142b4c2f0
namespace ns_init_iMaxFocusShadows {
// src: PC_PDB_2019 0x142b4c2f0: iMaxFocusShadows. One definition, two functions: its dynamic initializer 0x142b4c2f0 and its atexit
// destructor 0x142c09810.
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
}   // namespace ns_init_iMaxFocusShadows

// @f4 0x142b4c350
namespace ns_init_iMaxFocusShadowsDialogue {
// src: PC_PDB_2019 0x142b4c350: iMaxFocusShadowsDialogue. One definition, two functions: its dynamic initializer 0x142b4c350 and its atexit
// destructor 0x142c09850.
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
}   // namespace ns_init_iMaxFocusShadowsDialogue

// @f4 0x142b4c3b0
namespace ns_init_iTiledLightingMinLights {
// src: PC_PDB_2019 0x142b4c3b0: iTiledLightingMinLights. One definition, two functions: its dynamic initializer 0x142b4c3b0 and its atexit
// destructor 0x142c09890.
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
}   // namespace ns_init_iTiledLightingMinLights

// @f4 0x142c09640
namespace ns_atexit_bComputeShaderDeferredTiledLighting {
// src: PC_PDB_2019 0x142b4c020: bComputeShaderDeferredTiledLighting. One definition, two functions: its dynamic initializer 0x142b4c020 and its atexit
// destructor 0x142c09640.
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
}   // namespace ns_atexit_bComputeShaderDeferredTiledLighting

// @f4 0x142c09680
namespace ns_atexit_bForceIgnoreSmoothness {
// src: PC_PDB_2019 0x142b4c080: bForceIgnoreSmoothness. One definition, two functions: its dynamic initializer 0x142b4c080 and its atexit
// destructor 0x142c09680.
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
}   // namespace ns_atexit_bForceIgnoreSmoothness

// @f4 0x142c096c0
namespace ns_atexit_bNVGodrays_ForceCasters {
// src: PC_PDB_2019 0x142b4c0e0: bNVGodrays_ForceCasters. One definition, two functions: its dynamic initializer 0x142b4c0e0 and its atexit
// destructor 0x142c096c0.
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
}   // namespace ns_atexit_bNVGodrays_ForceCasters

// @f4 0x142c09700
namespace ns_atexit_bSinglePassDirShadow {
// src: PC_PDB_2019 0x142b4c140: bSinglePassDirShadow. One definition, two functions: its dynamic initializer 0x142b4c140 and its atexit
// destructor 0x142c09700.
SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
}   // namespace ns_atexit_bSinglePassDirShadow

// @f4 0x142c09740
namespace ns_atexit_bUseAutoDynamicResolution {
// src: PC_PDB_2019 0x142b4c1a0: bUseAutoDynamicResolution. One definition, two functions: its dynamic initializer 0x142b4c1a0 and its atexit
// destructor 0x142c09740.
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
}   // namespace ns_atexit_bUseAutoDynamicResolution

// @f4 0x142c09780
namespace ns_atexit_bZPrePass {
// src: PC_PDB_2019 0x142b4c200: bZPrePass. One definition, two functions: its dynamic initializer 0x142b4c200 and its atexit
// destructor 0x142c09780.
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
}   // namespace ns_atexit_bZPrePass

// @f4 0x142c097d0
namespace ns_atexit_fBlendSplitDirShadow {
// src: PC_PDB_2019 0x142b4c280: fBlendSplitDirShadow. One definition, two functions: its dynamic initializer 0x142b4c280 and its atexit
// destructor 0x142c097d0.
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);
}   // namespace ns_atexit_fBlendSplitDirShadow

// @f4 0x142c09810
namespace ns_atexit_iMaxFocusShadows {
// src: PC_PDB_2019 0x142b4c2f0: iMaxFocusShadows. One definition, two functions: its dynamic initializer 0x142b4c2f0 and its atexit
// destructor 0x142c09810.
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
}   // namespace ns_atexit_iMaxFocusShadows

// @f4 0x142c09850
namespace ns_atexit_iMaxFocusShadowsDialogue {
// src: PC_PDB_2019 0x142b4c350: iMaxFocusShadowsDialogue. One definition, two functions: its dynamic initializer 0x142b4c350 and its atexit
// destructor 0x142c09850.
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
}   // namespace ns_atexit_iMaxFocusShadowsDialogue

// @f4 0x142c09890
namespace ns_atexit_iTiledLightingMinLights {
// src: PC_PDB_2019 0x142b4c3b0: iTiledLightingMinLights. One definition, two functions: its dynamic initializer 0x142b4c3b0 and its atexit
// destructor 0x142c09890.
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
}   // namespace ns_atexit_iTiledLightingMinLights
