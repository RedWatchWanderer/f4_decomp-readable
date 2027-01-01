#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <new>
#include "types/BSShaderMaterial.h"

// The engine routes every heap allocation through its memory manager.
inline void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
inline void operator delete[](void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

int FormatTextBuffer(char* apBuffer, uint64_t auiSize, const char* apFormat, ...);
void ProcessForwardableRequest(void* apObject, void* apData);

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t auiSize, uint32_t auiReserve)
    {
        // Count cleared and the functor named here, as the array template's constructor does
        size = 0;
        uint32_t uiReserve = auiReserve > auiSize ? auiReserve : auiSize;
        BSTArrayAllocatorFunctor<TAllocator> functor(this);
        if (InitialReserve(functor, uiReserve, sizeof(T)) && auiSize)
            size = auiSize;
    }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t auiSize, uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiSize, auiReserve) {}
};

namespace BSGraphics
{
    class Texture;

    // Stand-in: the renderer's vertex and index data of one shape.
    class TriShape
    {
    public:
        uint64_t uiVertexDesc;
    };

    // Stand-in: the renderer.
    class Renderer
    {
    public:
        TriShape* CreateTriShape(const BSScrapArray<TriShape*>& arShapes);
        void Lock();
        void Unlock();
    };

    extern Renderer gRenderer;
}

// Stand-in: NiObject with its virtual slots.
class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();

protected:
    NiObject();
};

// Stand-in: a texture and its renderer texture.
class NiTexture : public NiObject
{
public:
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t spStream_pPtr;
    BSGraphics::Texture* pRendererTexture;   // 0x38
};

// Stand-in: the texture set interface.
class BSTextureSet : public NiObject
{
public:
    virtual const BSFixedString* GetTextureFilenameFS(unsigned int aeType);   // slot 40
    virtual void GetTextureFilename();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void SetTextureFilename(unsigned int aeType, const char* apName);   // slot 44
};

// Stand-in: the shader texture set (0x60 bytes).
class BSShaderTextureSet : public BSTextureSet
{
public:
    BSShaderTextureSet() {}

    BSFixedString Textures[10];   // 0x10
};

class BSLightingShaderMaterialEnvmap;

// Stand-in: the lighting material base (0xc0 bytes).
class BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialBase();
    virtual ~BSLightingShaderMaterialBase();
    virtual void Create();
    virtual void CopyMembers();
    virtual void ComputeCRC32();
    virtual void GetDefault();
    virtual void GetFeature();
    virtual void GetType();
    virtual void ReceiveValuesFromRootMaterial();
    virtual void DoIsCopy();
    virtual BSLightingShaderMaterialEnvmap* GetEnvmapMaterial();   // slot 9

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiPointer<NiTexture> spDiffuseTexture;       // 0x48
    NiPointer<NiTexture> spNormalTexture;        // 0x50
    NiPointer<NiTexture> spRimSoftLightingTexture;  // 0x58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;    // 0x60
    NiPointer<NiTexture> spLookupTexture;        // 0x68
    NiPointer<NiTexture> spWrinkleTexture;       // 0x70
    NiPointer<BSTextureSet> spTextureSet;        // 0x78
    uint64_t unk80;
    uint32_t fSmoothness;
    uint32_t fSpecularColorScale;
    uint32_t fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    uint32_t fSubSurfaceLightRolloff;
    uint32_t fRimLightPower;
    uint32_t fBackLightPower;
    uint32_t fLookupScale;
    uint32_t LoadTextureSetLock_uiLock;
};

class BSLightingShaderMaterial : public BSLightingShaderMaterialBase
{
};

// Stand-in: the glow-map material (0xd0 bytes).
class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialGlowmap();
    virtual ~BSLightingShaderMaterialGlowmap();

    NiPointer<NiTexture> spGlowTexture;   // 0xc0
    uint64_t unkc8;
};

// Stand-in: the environment-map material (0xe0 bytes).
class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    BSLightingShaderMaterialEnvmap();
    virtual ~BSLightingShaderMaterialEnvmap();

    NiPointer<NiTexture> spEnvTexture;       // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;   // 0xc8
    float fEnvmapScale;                      // 0xd0
    uint32_t unkd4;
    uint64_t unkd8;
};

class NiColor;

// Stand-in: the shader property.
class BSShaderProperty : public NiObject
{
public:
    void SetFlag(unsigned int auiFlag, bool abValue);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual unsigned int GetType() const;   // slot 54

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;                                  // 0x30
    uint64_t kRenderPassList_pPassList;
    uint64_t kDebugRenderPassList_pPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    BSLightingShaderMaterialBase* pMaterial;         // 0x58
};

// Stand-in: the lighting shader property (0xe8 bytes).
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    BSLightingShaderProperty();

    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t pDepthRenderPass;
    uint64_t kForwardPassList_pPassList;
    NiColor* pEmitColor;       // 0xb8
    uint64_t rootName_pData;
    float fEmitColorScale;     // 0xc8
    uint32_t fForcedDarkness;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
};

// Stand-in: the alpha property.
class NiAlphaProperty : public NiObject
{
public:
    bool GetAlphaTesting() const { return ((m_uFlags >> 9) & 1) != 0; }

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    unsigned short m_uFlags;         // 0x28
    unsigned char m_ucAlphaTestRef;   // 0x2a
};

// Stand-in: a bounding sphere.
class NiBound
{
public:
    // The copy goes through the centre-and-radius setter (radius read by value first)
    NiBound& operator=(const NiBound& arBound)
    {
        SetCenterAndRadius(arBound.m_kCenter, arBound.m_fRadius);
        return *this;
    }

    void SetCenterAndRadius(const NiPoint3& arCenter, float afRadius)
    {
        m_kCenter = arCenter;
        m_fRadius = afRadius;
    }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiNode;

// Stand-in: the scene-graph object (0x120 bytes).
class NiAVObject : public NiObject
{
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateBound();   // slot 51

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiNode* m_pkParent;            // 0x28
    NiTransform m_kLocal;          // 0x30
    NiTransform m_kWorld;          // 0x70
    NiTransform m_kPreviousWorld;  // 0xb0
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
};

// Stand-in: NiNode's child management slots.
class NiNode : public NiAVObject
{
public:
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58
    virtual void InsertChildAt();
    virtual void Virtual60();
    virtual void DetachChild(NiAVObject* apChild);   // slot 61
};

// Stand-in: the geometry members used here.
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                           // 0x120
    NiPointer<NiAlphaProperty> spAlphaProperty;    // 0x130
    NiPointer<BSShaderProperty> spShaderProperty;  // 0x138
    uint64_t spSkinInstance_m_pObject;
    BSGraphics::TriShape* pRendererData;           // 0x148
    uint64_t uiVertexDesc;
    uint64_t VertexDesc;                           // 0x158
};

class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;     // 0x160
    unsigned short VertexCount;     // 0x164
    uint64_t unk168;
};

// Stand-in: the update parameters.
class NiCamera;
struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// Stand-in: a colour.
class NiColor
{
public:
    NiColor() {}
    // Member-wise assignment and a copy-then-scale product decide the colour registers
    NiColor& operator=(const NiColor& arColor) { r = arColor.r; g = arColor.g; b = arColor.b; return *this; }
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    NiColor operator*(float afScale) const
    {
        NiColor kResult = *this;
        kResult.r *= afScale;
        kResult.g *= afScale;
        kResult.b *= afScale;
        return kResult;
    }

    float r;
    float g;
    float b;
};

// Stand-in: an RGBA colour.
class NiColorA
{
public:
    NiColorA() {}
    NiColorA(const NiColor& arColor, float afA) : r(arColor.r), g(arColor.g), b(arColor.b), a(afA) {}
    NiColorA& operator=(const NiColorA& arColor) { r = arColor.r; g = arColor.g; b = arColor.b; a = arColor.a; return *this; }

    float r;
    float g;
    float b;
    float a;
};

// Stand-in: the per-shape input of a combined shape (0x5c bytes).
struct CombinedGeomData
{
    uint32_t uiParam00;
    uint32_t uiParam04;
    uint32_t uiParam08;
    uint32_t uiParam0c;
    NiColorA EmitColor;
    float fParam20;
    float fParam24;
    float fParam28;
    uint32_t unk2c;
    float fEnvParam30;
    float fEnvParam34;
    float fEnvParam38;
    uint32_t uiEnvParam3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t uiParam54;
    float fEnvmapScale;
};

// Stand-in: the per-shape data the combined shape keeps (0xf0 bytes).
struct CombinedSubGeomData
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, pDepthRenderPass, unkb0, unkb8, rootName_pData, unkc8;
    NiBound ModelBound;      // 0xd0
    NiNode* pParentNode;     // 0xe0
    uint64_t unke8;
};

class BSCombinedTriShape : public BSTriShape
{
public:
    // Stand-in: the texture arrays of the combined shape (5 entries).
    struct TextureArrayInfo
    {
        struct Entry
        {
            Entry() : TexIndicesA_pElements(0), TexIndicesA_uiNumElements(0) {}
            ~Entry()
            {
                if (TexIndicesA_pElements)
                {
                    delete[] TexIndicesA_pElements;
                    TexIndicesA_pElements = 0;
                }
            }

            char* TexIndicesA_pElements;
            unsigned int TexIndicesA_uiNumElements;
            char* pLoadDescs;
            uint64_t m_spControllers_m_pObject;
            uint64_t pExtra;
        };

        void Initialize(unsigned int auiCount);

        Entry Descs[5];
    };

    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, true); }

    BSCombinedTriShape(void* apTriShape, uint64_t auiVertexDesc, unsigned int auiNumVertices, unsigned int auiNumTriangles,
                       unsigned int auiNumSubGeoms, unsigned int auiDataStride, void* apData, BSGraphics::Texture** appEnvMapTextures);

    void SetTextureFileName(unsigned int auiSlot, unsigned int auiIndex, const BSFixedString& arName);
    void SetSubGeomLocalTransform(const NiTransform& arTransform, unsigned int auiIndex);
    void SetupCombinedData();
    void UpdateMaterialData(TextureArrayInfo& arInfo);
    void CheckModelBounds();

    uint64_t unk170, unk178, unk180, unk188, unk190;
    NiPointer<NiTexture> spDiffuseArray;      // 0x198
    NiPointer<NiTexture> spNormalArray;       // 0x1a0
    NiPointer<NiTexture> spSmoothSpecArray;   // 0x1a8
    NiPointer<NiTexture> spGlowArray;         // 0x1b0
    NiPointer<NiTexture> spLookupArray;       // 0x1b8
    CombinedSubGeomData* WorldDatas_pBuffer;        // 0x1c0
    uint64_t unk1c8, unk1d0, pCombinedData, pDynamicData, pMaterialData, pLocalMaterialData, unk1f8, EnvMapArray_pBuffer, unk208, unk210;
};

class lambda_b27fa9bdf2ab79b38a35d3cda3a059c4
{
public:
    void operator()(unsigned int auiSlot) const;

    BSCombinedTriShape::TextureArrayInfo& texarrayInfos;
    BSGraphics::Texture* (&aptextures)[5];
    unsigned int auiCount;
};

class lambda_2eb45f00d0c980f09e44b0a06e615034
{
public:
    void BSShaderUtil_lambda_2eb45f00_operator_call(unsigned int auiSlot) const;

    BSTextureSet* pTextureSet;
    BSCombinedTriShape::TextureArrayInfo& texarrayInfos;
    unsigned int (&uiShaderpropertyTexType)[5];
    BSGraphics::Texture* (&aptextures)[5];
    unsigned int uiIndex;
};

namespace BSResource
{
    class ModelEntryDBBase;
    class TextureEntryDBBase;

    class lambda_096f9708f2372f950351b726afc2777c
    {
    public:
        ModelEntryDBBase* pDB;
    };

    class lambda_8c53fafb9c5ce9214ccdb7c04be0709e
    {
    public:
        TextureEntryDBBase* pDB;
    };

    // Stand-in: the model database's bucket queue.
    class ModelEntryBucketQueue
    {
    public:
        void BSResource_EntryBucketQueue_Process_lambda_096f9708(lambda_096f9708f2372f950351b726afc2777c& arFunctor);
    };

    // Stand-in: the texture database's bucket queue.
    class TextureEntryBucketQueue
    {
    public:
        void BSResource_EntryBucketQueue_Process_lambda_8c53fafb(lambda_8c53fafb9c5ce9214ccdb7c04be0709e& arFunctor);
    };

    // Stand-in: the model database body.
    class ModelEntryDBBase
    {
    public:
        // The database's inline queue processing
        void ProcessQueue()
        {
            lambda_096f9708f2372f950351b726afc2777c kFunctor = { this };
            for (unsigned int i = 0; i < 512; ++i)
                kQueue.BSResource_EntryBucketQueue_Process_lambda_096f9708(kFunctor);
        }

        uint64_t unk00[0x110c0];
        ModelEntryBucketQueue kQueue;   // 0x88600
    };

    // Stand-in: the texture database body.
    class TextureEntryDBBase
    {
    public:
        // The database's inline queue processing
        void ProcessQueue()
        {
            lambda_8c53fafb9c5ce9214ccdb7c04be0709e kFunctor = { this };
            for (unsigned int i = 0; i < 64; ++i)
                kQueue.BSResource_EntryBucketQueue_Process_lambda_8c53fafb(kFunctor);
        }

        uint64_t unk00[0x44c0];
        TextureEntryBucketQueue kQueue;   // 0x22600
    };

    class ModelEntryDB
    {
    public:
        uint64_t unk00[0x20];
        ModelEntryDBBase kBase;   // 0x100
    };

    class TextureEntryDB
    {
    public:
        uint64_t unk00[0x20];
        TextureEntryDBBase kBase;   // 0x100
    };
}

extern BSResource::ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern BSResource::TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

class BSShaderUtil
{
public:
    static void CombineSortedObjects(NiNode* apParent, BSTriShape** apGeoms, unsigned int auiCount, bool aDetachGeometries);
};

// src: PC_PDB_2019 0x142820e60
void BSShaderUtil::CombineSortedObjects(NiNode* apParent, BSTriShape** apGeoms, unsigned int auiCount, bool aDetachGeometries)
{
    CombinedGeomData* pmaterialData = new CombinedGeomData[auiCount];
    BSScrapArray<BSGraphics::TriShape*> ptrishapes(auiCount, auiCount);
    BSCombinedTriShape::TextureArrayInfo texarrayInfos;
    texarrayInfos.Initialize(auiCount);

    unsigned int uiNumVertices = 0;
    bool bTwoSided = false;
    bool bAlphaTest = false;
    bool bEnvMap = false;
    unsigned int uiNumTriangles = 0;
    unsigned int uiNumCombined = 0;
    unsigned int uitotalObjects = 0;
    bool bDecal = false;
    bool bGlowMap = false;
    bool bGrayscale = false;
    unsigned int uiShaderpropertyTexType[5] = { 0, 1, 7, 2, 3 };

    for (unsigned int i = 0; i < auiCount; ++i)
    {
        // The comparison added as a count gives the branch-free form
        uitotalObjects += apGeoms[i]->spShaderProperty->GetType() == 8;
    }

    BSGraphics::Texture* EnvMapTextures[512];
    for (unsigned int i = 0; i < auiCount; ++i)
    {
        BSTriShape* pGeom = apGeoms[i];
        BSShaderProperty* pProperty = pGeom->spShaderProperty;
        if (pProperty->GetType() != 8)
            continue;

        // Each flag test written as a greater-than-zero comparison
        uint64_t uiFlags = pProperty->ulFlags;
        bDecal |= (uiFlags & 0x4000000) > 0;
        bTwoSided |= (uiFlags & 0x1000000000) > 0;
        bGlowMap |= (uiFlags & 0x4000000000) > 0;
        bEnvMap |= (uiFlags & 0x80) > 0;
        bGrayscale |= (uiFlags & 0x10) > 0;

        ptrishapes[uiNumCombined] = pGeom->pRendererData;
        uiNumVertices += pGeom->VertexCount;
        NiAlphaProperty* palpha = pGeom->spAlphaProperty;
        uiNumTriangles += pGeom->TriangleCount;

        BSLightingShaderProperty* pLighting = static_cast<BSLightingShaderProperty*>(pProperty);
        BSLightingShaderMaterialBase* pMaterial = pProperty->pMaterial;
        // Each store indexes the buffer itself (no reference local), keeping the buffer in a saved register
        pmaterialData[uiNumCombined].uiParam00 = pMaterial->fSmoothness;
        pmaterialData[uiNumCombined].uiParam04 = pMaterial->fSpecularColorScale;
        pmaterialData[uiNumCombined].uiParam08 = pMaterial->fBackLightPower;
        pmaterialData[uiNumCombined].uiParam0c = pMaterial->fSubSurfaceLightRolloff;
        pmaterialData[uiNumCombined].EmitColor = NiColorA(*pLighting->pEmitColor * pLighting->fEmitColorScale, 0.0f);
        pmaterialData[uiNumCombined].uiParam54 = pMaterial->fLookupScale;
        pmaterialData[uiNumCombined].fParam20 = pMaterial->fWetnessControl_SpecScale;
        pmaterialData[uiNumCombined].fParam24 = pMaterial->fWetnessControl_SpecPowerScale;
        pmaterialData[uiNumCombined].fParam28 = pMaterial->fWetnessControl_SpecMin;
        pmaterialData[uiNumCombined].fParam28 = pMaterial->fWetnessControl_Metalness;

        if (bEnvMap)
        {
            BSLightingShaderMaterialEnvmap* penvmat = pMaterial->GetEnvmapMaterial();
            pmaterialData[uiNumCombined].fEnvmapScale = penvmat ? penvmat->fEnvmapScale : 0.0f;
            pmaterialData[uiNumCombined].fEnvParam30 = penvmat ? penvmat->fWetnessControl_EnvMapScale : 0.0f;
            pmaterialData[uiNumCombined].fEnvParam34 = penvmat ? penvmat->fWetnessControl_FresnelPower : 0.0f;
            pmaterialData[uiNumCombined].fEnvParam38 = penvmat ? penvmat->fWetnessControl_Metalness : 0.0f;
            pmaterialData[uiNumCombined].uiEnvParam3c = 0;
            EnvMapTextures[i] = penvmat && penvmat->spEnvTexture ? penvmat->spEnvTexture->pRendererTexture : 0;
        }
        else
        {
            pmaterialData[uiNumCombined].fEnvmapScale = 0.0f;
            pmaterialData[uiNumCombined].fEnvParam30 = -1.0f;
            pmaterialData[uiNumCombined].fEnvParam34 = 1.0f;
            pmaterialData[uiNumCombined].fEnvParam38 = 0.0f;
            pmaterialData[uiNumCombined].uiEnvParam3c = 0;
            EnvMapTextures[i] = 0;
        }

        if (palpha && palpha->GetAlphaTesting())
        {
            bAlphaTest = true;
            float fRef = palpha->m_ucAlphaTestRef * (1.0f / 255.0f) + 0.00392152928f;
            pmaterialData[uiNumCombined].EmitColor.a = fRef;
            if (palpha->m_ucAlphaTestRef == 4)
                pmaterialData[uiNumCombined].EmitColor.a = fRef + 1.0f / 255.0f;
        }

        if (uitotalObjects > 1)
        {
            NiTexture* pniTexA[5];
            pniTexA[0] = pMaterial->spDiffuseTexture;
            pniTexA[1] = pMaterial->spNormalTexture;
            pniTexA[2] = pMaterial->spSmoothnessSpecMaskTexture;
            pniTexA[3] = bGlowMap ? static_cast<NiTexture*>(static_cast<BSLightingShaderMaterialGlowmap*>(pMaterial)->spGlowTexture) : 0;
            pniTexA[4] = bGrayscale ? static_cast<NiTexture*>(pMaterial->spLookupTexture) : 0;
            BSGraphics::Texture* aptextures[5];
            aptextures[0] = pniTexA[0]->pRendererTexture;
            aptextures[1] = pniTexA[1]->pRendererTexture;
            aptextures[2] = pniTexA[2]->pRendererTexture;
            aptextures[3] = bGlowMap ? pniTexA[3]->pRendererTexture : 0;
            aptextures[4] = bGrayscale ? pniTexA[4]->pRendererTexture : 0;

            if (uiNumCombined == 0)
            {
                lambda_b27fa9bdf2ab79b38a35d3cda3a059c4 initLoadDesc = { texarrayInfos, aptextures, auiCount };
                initLoadDesc(0);
                initLoadDesc(1);
                initLoadDesc(2);
                if (aptextures[3])
                    initLoadDesc(3);
                if (aptextures[4])
                    initLoadDesc(4);
            }

            lambda_2eb45f00d0c980f09e44b0a06e615034 addToLoadDescs = { pMaterial->spTextureSet, texarrayInfos, uiShaderpropertyTexType, aptextures, uiNumCombined };
            addToLoadDescs.BSShaderUtil_lambda_2eb45f00_operator_call(0);
            addToLoadDescs.BSShaderUtil_lambda_2eb45f00_operator_call(1);
            addToLoadDescs.BSShaderUtil_lambda_2eb45f00_operator_call(2);
            if (aptextures[3])
                addToLoadDescs.BSShaderUtil_lambda_2eb45f00_operator_call(3);
            if (aptextures[4])
                addToLoadDescs.BSShaderUtil_lambda_2eb45f00_operator_call(4);
        }
        ++uiNumCombined;
    }

    if (uiNumCombined == 1)
    {
        delete[] pmaterialData;
    }
    else if (uiNumCombined > 1)
    {
        BSGraphics::TriShape* ptrishape = BSGraphics::gRenderer.CreateTriShape(ptrishapes);
        BSCombinedTriShape* pCombined = new BSCombinedTriShape(ptrishape, ptrishape->uiVertexDesc, uiNumVertices, uiNumTriangles, uiNumCombined, sizeof(CombinedGeomData), pmaterialData, EnvMapTextures);
        delete[] pmaterialData;

        BSLightingShaderProperty* pProperty = new BSLightingShaderProperty;
        pProperty->SetFlag(0x25, (ptrishape->uiVertexDesc & 0x802000000000000) != 0);
        pProperty->SetFlag(0x1a, bDecal);
        pProperty->SetFlag(0x24, bTwoSided);
        pProperty->SetFlag(0x26, bGlowMap);
        pProperty->SetFlag(0x39, bAlphaTest);
        pProperty->SetFlag(9, !bDecal);
        pProperty->SetFlag(7, bEnvMap);
        pProperty->SetFlag(4, bGrayscale);

        for (unsigned int i = 0; i < auiCount; ++i)
        {
            BSShaderProperty* pprop = apGeoms[i]->spShaderProperty;
            if (pprop->GetType() == 8)
            {
                BSTextureSet* pTextureSet = pprop->pMaterial->spTextureSet;
                for (unsigned int j = 0; j < 5; ++j)
                    pCombined->SetTextureFileName(j, i, *pTextureSet->GetTextureFilenameFS(uiShaderpropertyTexType[j]));
            }
            BSTriShape* pGeom = apGeoms[i];
            if (pCombined)
            {
                pCombined->SetSubGeomLocalTransform(pGeom->m_kLocal, i);
                pCombined->WorldDatas_pBuffer[i].ModelBound.SetCenterAndRadius(pGeom->kModelBound.m_kCenter, pGeom->kModelBound.m_fRadius);
                pCombined->WorldDatas_pBuffer[i].pParentNode = pGeom->m_pkParent;
            }
            if (aDetachGeometries)
            {
                pGeom->m_pkParent->DetachChild(pGeom);
                apGeoms[i] = 0;
            }
            else
            {
                pGeom->SetAppCulled(true);
            }
        }

        BSGraphics::gRenderer.Lock();
        pCombined->SetupCombinedData();
        BSGraphics::gRenderer.Unlock();
        pCombined->UpdateBound();

        BSLightingShaderMaterial newlmat;
        BSLightingShaderMaterialGlowmap newgmat;
        BSLightingShaderMaterialEnvmap newemat;
        BSLightingShaderMaterialBase* pnewmat = &newlmat;

        BSShaderTextureSet* pTextureSet = new BSShaderTextureSet;
        pCombined->UpdateMaterialData(texarrayInfos);
        for (unsigned int i = 0; i < 5; ++i)
        {
            delete[] texarrayInfos.Descs[i].pLoadDescs;
            texarrayInfos.Descs[i].pLoadDescs = 0;
        }

        char buf[256];
        NiTexture* pdiff = pCombined->spDiffuseArray;
        FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pdiff);
        pTextureSet->SetTextureFilename(0, buf);
        NiTexture* pnormal = pCombined->spNormalArray;
        FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pnormal);
        pTextureSet->SetTextureFilename(1, buf);
        NiTexture* pSmoothSpec = pCombined->spSmoothSpecArray;
        FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pSmoothSpec);
        pTextureSet->SetTextureFilename(7, buf);
        if (bGlowMap)
        {
            NiTexture* pGlow = pCombined->spGlowArray;
            FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pGlow);
            pTextureSet->SetTextureFilename(2, buf);
            newgmat.spGlowTexture = pGlow;
            pnewmat = &newgmat;
        }
        if (bGrayscale)
        {
            NiTexture* pLookup = pCombined->spLookupArray;
            FormatTextBuffer(buf, sizeof(buf), "TextureArray%p", pLookup);
            pTextureSet->SetTextureFilename(3, buf);
            pnewmat->spLookupTexture = pLookup;
        }
        pnewmat->spDiffuseTexture = pdiff;
        pnewmat->spNormalTexture = pnormal;
        pnewmat->spSmoothnessSpecMaskTexture = pSmoothSpec;
        pnewmat->spTextureSet = pTextureSet;
        pProperty->SetMaterial(reinterpret_cast<BSShaderMaterial*>(pnewmat), false);
        pCombined->spShaderProperty = pProperty;
        pCombined->CheckModelBounds();
        apParent->AttachChild(pCombined, true);
        NiUpdateData ud;
        ProcessForwardableRequest(pCombined, &ud);

        BSTSingletonSDMBase_pinstanceS_BSModelDB->kBase.ProcessQueue();
        BSTSingletonSDMBase_pinstanceS_BSTextureDB->kBase.ProcessQueue();
    }
}
