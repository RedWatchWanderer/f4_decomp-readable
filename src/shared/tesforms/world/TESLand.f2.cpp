// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "NiPoint2.h"
#include "NiPointer.h"
#include <math.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/NiColorA.h"
#include "shared/TESChildCell.h"
#include "shared/QueuedFile.h"
#include "hknpCollisionTypes.h"
#include "types/ScrapHeap.h"
#include "types/NiCamera.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/BSTriShape.h"
#include "types/TESLandTexture.h"
#include "types/tagPOINT.h"
#include "types/CHAR_NORM.h"
#include "types/OBJ_LAND.h"
#include "types/COORD_DATA.h"

// @f4 0x14039ddc0  shared/tesforms/world/TESLand.cpp:3739
namespace ns_TESObjectLAND_AdjustTextureArrays {
class TESGrass;
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned*);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();
};
class TESObjectLAND {
public:
    struct LoadedLandData {
        class NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        signed char pNormals[4][289][3];
        struct SavedShapes : BSTArrayHeapAllocator, BSTArrayBase {} SaveLoadHfDataA;
        class BSTriShape* spGeom[4];
        class BSTriShape* spBorder;
        struct { float x, y; } HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX, iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };
    char formAndCell[0x28];
    unsigned char Data[8];
    class TESObjectCELL* pParentCell;
    class QueuedFile* spQueuedTextures;
    LoadedLandData* pLoadedData;
    static void RemoveTextureFromArrays(unsigned char, unsigned short, LoadedLandData*, bool);
    void SetNewDefaultTexture(unsigned char, unsigned short);
    float GetTexturePercent(unsigned char block, unsigned short vertex, unsigned short index) {
        float percent = 0.0f;
        if (block < 4 && vertex < 289 && index < 12 && pLoadedData)
            percent = pLoadedData->pPercentArrays[block][vertex][index] / 255.0f;
        return percent;
    }
    void AdjustTextureArrays();
};

// src: PC_PDB_2019 0x14039ddc0
void TESObjectLAND::AdjustTextureArrays() {
    const unsigned short verticesPerBlock = 17 * 17;
    const unsigned short layersPerBlock = 12;
    const unsigned char numBlocks = 4;
    const float inverseVertexCount = 1.0f / verticesPerBlock;
    const float minimumCoverage = 0.001f;
    const float grassPenalty = 1000.0f;
    const float unusedDefault = -2000.0f;
    if (!pLoadedData) return;
    for (unsigned char iblock = 0; iblock < numBlocks; ++iblock) {
        for (unsigned short itex = 0; itex < layersPerBlock; ++itex) {
            if (pLoadedData->pQuadTextureArray[iblock][itex]) {
                float total = 0.0f;
                if (iblock < numBlocks && itex < layersPerBlock && pLoadedData) {
                    for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex)
                        total += GetTexturePercent(iblock, vertex, itex);
                }
                const float fblockuse = total * inverseVertexCount;
                if (fblockuse < minimumCoverage)
                    pLoadedData->pQuadTextureArray[iblock][itex] = 0;
            }
        }
        unsigned short itexcount = layersPerBlock;
        for (unsigned short itex = 0; itex < itexcount; ++itex) {
            while (!pLoadedData->pQuadTextureArray[iblock][itex] && itex < itexcount) {
                RemoveTextureFromArrays(iblock, itex, pLoadedData, true);
                --itexcount;
            }
        }
        MemoryManager* memory = MemoryManager::GetSingleton();
        const size_t textureSlots = itexcount + 1;
        const size_t bytes = textureSlots * sizeof(float);
        float* ptotaluse = static_cast<float*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
        memset(ptotaluse, 0, bytes);
        for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex) {
            float fnondefault = 0.0f;
            for (unsigned short itex = 0; itex < itexcount; ++itex) {
                float percent = GetTexturePercent(iblock, vertex, itex);
                ptotaluse[itex] += percent;
                fnondefault += percent;
            }
            if (fnondefault < 1.0f) {
                const float defaultPercent = 1.0f - fnondefault;
                ptotaluse[itexcount] += defaultPercent;
            }
        }
        const unsigned short noTexture = 0xffff;
        unsigned short inewdefault = noTexture;
        TESLandTexture* texture = iblock < numBlocks && pLoadedData ? pLoadedData->pDefQuadTexture[iblock] : 0;
        BSSimpleList<TESGrass*>* grass = texture ? texture->GetGrassList() : 0;
        float bestScore = ptotaluse[itexcount];
        const float defaultMean = bestScore * inverseVertexCount;
        if (defaultMean < minimumCoverage) bestScore = unusedDefault;
        else {
            bool defaultHasGrass = grass && grass->m_item;
            bestScore -= defaultHasGrass ? grassPenalty : 0.0f;
        }
        for (unsigned short itex = 0; itex < itexcount; ++itex) {
            TESLandTexture* layer = iblock < numBlocks && itex < layersPerBlock && pLoadedData ? pLoadedData->pQuadTextureArray[iblock][itex] : 0;
            BSSimpleList<TESGrass*>* layerGrass = layer ? layer->GetGrassList() : 0;
            const bool layerHasGrass = layerGrass && layerGrass->m_item;
            const float fgrasstexoffset = layerHasGrass ? grassPenalty : 0.0f;
            float score = ptotaluse[itex] - fgrasstexoffset;
            if (score > bestScore) {
                bestScore = score;
                inewdefault = itex;
            }
        }
        if (inewdefault != noTexture) SetNewDefaultTexture(iblock, inewdefault);
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(ptotaluse);
    }
}
}   // namespace ns_TESObjectLAND_AdjustTextureArrays

// @f4 0x14039e290  shared/tesforms/world/TESLand.cpp:3864
namespace ns_TESObjectLAND_SetNewDefaultTexture {
class TESLandTexture;
class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectLAND : TESForm, TESChildCell; 0x48 bytes)
class QueuedFile;
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    // src: reasoned layout of the loaded data (only the quad texture tables and the per-vertex alphas are used here)
    struct LoadedLandData
    {
        unsigned char ucPad0000[0x1230];
        unsigned char pPercentArrays[4][289][12];     // 0x1230
        unsigned char ucPad4860[0x63c0 - 0x4860];
        TESLandTexture* pDefQuadTexture[4];               // 0x63c0
        TESLandTexture* pQuadTextureArray[4][12];         // 0x63e0
    };

    void SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex);

    // src: reasoned name (one vertex's alpha of a quad texture, 0..1; 0 when out of range or unloaded)
    float GetQuadTextureAlpha(unsigned char acBlock, unsigned short asVertex, unsigned short asTexture) const
    {
        float fAlpha = 0.0f;
        if (asVertex < 289 && asTexture < 12 && pLoadedData)
            fAlpha = pLoadedData->pPercentArrays[acBlock][asVertex][asTexture] * (1.0f / 255.0f);
        return fAlpha;
    }

    unsigned char Data[8];          // 0x28 OBJ_LAND (not used here)
    TESObjectCELL* pParentCell;     // 0x30
    QueuedFile* spQueuedTextures;         // 0x38 NiPointer<QueuedFile> (not used here)
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x14039e290
void TESObjectLAND::SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex)
{
    if (acBlock < 4 && asNewDefaultIndex < 12 && pLoadedData)
    {
        TESLandTexture* polddefault = pLoadedData->pDefQuadTexture[acBlock];
        pLoadedData->pDefQuadTexture[acBlock] = pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex];
        pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex] = polddefault;
        for (unsigned short ivert = 0; ivert < 289; ++ivert)
        {
            float foldtotal = 0.0f;
            for (unsigned short itex = 0; itex < 12; ++itex)
                foldtotal += GetQuadTextureAlpha(acBlock, ivert, itex);
            float folddefpercent = 1.0f - foldtotal;
            if (folddefpercent < 0.0f)
                folddefpercent = 0.0f;
            pLoadedData->pPercentArrays[acBlock][ivert][asNewDefaultIndex] = (unsigned char)(folddefpercent * 255.0f);
        }
    }
}
}   // namespace ns_TESObjectLAND_SetNewDefaultTexture

// @f4 0x1403a18f0  shared/tesforms/world/TESLand.cpp:2837
namespace ns_TESObjectLAND_Attach3D {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t tlsIndex);

extern __declspec(thread) int32_t etMemContextS;


extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern NiPoint3 NiPoint3_ZERO;
extern void UpdateGrassVisibility();

struct TESObjectLAND;
struct TESObjectCELL;
struct NiAVObject;
struct hknpBSMaterialProperties;

struct NiPoint2 {
    float x;
    float y;
};

struct NiUpdateData {
    float fTime;
    uint32_t pad04;
    NiCamera* pCamera;
    uint32_t Flags;
    uint32_t RenderObjects;
    uint32_t FadeNodeDepth;

    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

struct BSTTuple_void_void_bool_void_ptr {
    void (*First)();
    TESObjectCELL* Second;
};

extern bool TES_IsCellLoaded(void* manager, TESObjectCELL* cell, bool flag);
extern void* TESObjectCELL_GetChildNode(TESObjectCELL* cell, uint32_t index);
extern bool TESForm_IsCreated(TESObjectLAND* land);
extern void* TESObjectLAND_GetMainTexture_uchar(TESObjectLAND* land, uint8_t quad, uint16_t vert);
extern void TESObjectLAND_UpdateCullState(TESObjectLAND* land);
extern void TESObjectLAND_GetMinMaxBlockHeight(TESObjectLAND* land, NiPoint2* outBounds, uint32_t quad);
extern void TESObjectLAND_CreateCellHfCollision(TESObjectLAND* land, void* unk, uint16_t* materialIds, hknpBSMaterialProperties* props, uint32_t count, bool flag);
extern void TESObjectLAND_MakeLandTriStrips(TESObjectLAND* land, uint8_t quad);
extern uint32_t TESLandTexture_GetHavokMaterialType(void* textureSet);
extern int32_t TESObjectCELL_GetDataX(TESObjectCELL* cell);
extern int32_t TESObjectCELL_GetDataY(TESObjectCELL* cell);
extern NiAVObject* TESObjectCELL_Get3D(TESObjectCELL* cell);
extern void NiAVObject_Update(NiAVObject* object, NiUpdateData* updateData);
extern uint16_t bhkUtilFunctions_AddTagForMaterial(hknpBSMaterialProperties* props, uint32_t materialId);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(void* manager, void* obj);
extern void BSPreCulledObjects_UpdateIDto3DMap(uint32_t formId, NiAVObject* node);
extern void BSPreCulledObjects_AddVisibilityCallBackForID(uint32_t formId, const BSTTuple_void_void_bool_void_ptr* cb);
extern void BSPreCulledObjects_AddVisibilityCallBackForObj(void* obj, const BSTTuple_void_void_bool_void_ptr* cb);

struct AllocContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

struct hkMemoryAllocator {
    virtual void VFunc00() = 0;
    virtual void* blockAlloc(int32_t numBytes) = 0;
};

struct hkMemoryRouter {
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* heap;
};

struct hkReferencedObject {
    virtual void VFunc00() {}
    virtual void VFunc08() {}
    virtual void getClassType() {}
    virtual void DeleteThisAndDeallocate() {}

    union {
        struct {
            uint16_t referenceCount;
            uint16_t memSizeAndFlags;
        };
        long refCountAndFlags;
    };

    hkReferencedObject() {
        referenceCount = 1;
        memSizeAndFlags = 0xffff;
    }

    void RemoveReference() {
        if (memSizeAndFlags != 0) {
            long oldVal;
            union {
                struct {
                    uint32_t refCount : 16;
                    uint32_t flags : 16;
                };
                long raw;
            } nextVal;
            do {
                oldVal = refCountAndFlags;
                nextVal.raw = oldVal;
                nextVal.refCount = nextVal.refCount - 1;
            } while (_InterlockedCompareExchange(&refCountAndFlags, nextVal.raw, oldVal) != oldVal);
            if (nextVal.refCount == 0) {
                DeleteThisAndDeallocate();
            }
        }
    }
};

struct hkArrayBase {
    void* data;
    uint32_t size;
    uint32_t capacityAndFlags;

    hkArrayBase() : data(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct hknpBSMaterialProperties : hkReferencedObject {
    hkArrayBase m_MaterialA;

    hknpBSMaterialProperties() {}
};

struct BSMultiBoundShape {
    virtual void VFunc00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void QType() = 0;
    virtual void QMultiBoundRadius() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void WithinFrustum() = 0;
    virtual void CompletelyWithinFrustum() = 0;
    virtual void GetNiBound() = 0;
    virtual void GetPointWithin() = 0;
    virtual void SetCenter(const NiPoint3& center) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    NiPoint3 center;
    uint32_t pad2C;
    NiPoint3 halfExtents;
};

struct BSMultiBound {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSMultiBoundShape* shape;
};

struct NiAVObject {
    virtual void VFunc00() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual NiAVObject* IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled(bool culled) = 0;
    virtual void GetObjectByName() = 0;
    virtual void SetSelectiveUpdateFlags() = 0;
    virtual void UpdateDownwardPass() = 0;
    virtual void UpdateSelectedDownwardPass() = 0;
    virtual void UpdateRigidDownwardPass() = 0;
    virtual void UpdateWorldBound() = 0;
    virtual void UpdateWorldData() = 0;
    virtual void UpdateTransformAndBounds() = 0;
    virtual void UpdateTransforms() = 0;
    virtual void PreAttachUpdate() = 0;
    virtual void PostAttachUpdate() = 0;
    virtual void OnVisible() = 0;
    virtual void AttachChild() = 0;
    virtual void InsertChildAt() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc208(bool flag, void* shape) = 0;

    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint8_t flags;
    uint8_t pad109;
    uint16_t pad10A;
    uint32_t pad10C;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
    uint32_t pad134;
    uint64_t unk138;
    BSMultiBound* multiBound;

    void Update() {
        NiUpdateData updateData;
        NiAVObject_Update(this, &updateData);
    }
};

struct TESObjectCELL {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;

    NiAVObject* GetLandNode() {
        NiAVObject* cellNode = TESObjectCELL_Get3D(this);
        if (cellNode && 2 < cellNode->m_kChildren_m_usSize) {
            return cellNode->m_kChildren_m_pBase[2];
        }
        return 0;
    }
};

struct LoadedLandData {
    NiAVObject* ppMesh[4];          // +0x0000
    NiPoint3 vertexPositions[4][289];  // +0x0020 .. +0x364F
    uint8_t vertexNormals[4][289][3];  // +0x3650 .. +0x43DB
    uint8_t vertexColors[4][289][3];   // +0x43DC .. +0x5167
    float vertexHeights[4][289];       // +0x5168 .. +0x6377
    uint64_t SaveLoadHfDataA_pBuffer;
    uint64_t unk6380;
    uint64_t unk6388;
    void* spGeom[4];               // +0x6390
    void* defaultTextures[4];          // +0x63B0
    void* quadTextures[4][6];          // +0x63D0
    float quadMinMax[4][2];            // +0x6490
    uint64_t unk64B0;
    uint64_t unk64B8;
    uint64_t unk64C0;
    uint64_t unk64C8;
    uint64_t unk64D0;
    uint64_t unk64D8;
    uint64_t unk64E0;
    uint64_t unk64E8;
    uint64_t unk64F0;
    uint64_t unk64F8;
    uint64_t unk6500;
    uint64_t unk6508;
    uint64_t unk6510;
    uint64_t unk6518;
    uint64_t unk6520;
    uint64_t unk6528;
    uint64_t unk6530;
    uint64_t unk6538;
    uint64_t unk6540;
    uint64_t unk6548;
    uint64_t unk6550;
    uint64_t unk6558;
    int32_t iCellX;                    // +0x6560
    int32_t iCellY;                    // +0x6564
};

struct TESObjectLAND {
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;             // +0x14
    uint64_t unk18;
    uint64_t unk20;
    uint32_t Data;          // +0x28
    uint32_t pad2C;
    TESObjectCELL* pParentCell;   // +0x30
    uint64_t spQueuedTextures_m_pObject;
    LoadedLandData* pLoadedData;  // +0x40

    bool IsFlag10() const {
        return ((Data >> 10) & 1) != 0;
    }

    int32_t GetCoordX() const {
        if (pLoadedData) {
            return pLoadedData->iCellX;
        }
        return pParentCell ? TESObjectCELL_GetDataX(pParentCell) : 0;
    }

    int32_t GetCoordY() const {
        if (pLoadedData) {
            return pLoadedData->iCellY;
        }
        return pParentCell ? TESObjectCELL_GetDataY(pParentCell) : 0;
    }

    void Attach3D(bool createPhysics);
};

void TESObjectLAND::Attach3D(bool abCreateHavokData) {
    if (!pLoadedData) {
        return;
    }

    AllocContextScope allocScope;
    allocScope.Enter(0x69);

    if (!pParentCell || !TESObjectCELL_Get3D(pParentCell)) {
        allocScope.Leave();
        return;
    }

    if (TESForm_IsCreated(this) && !IsFlag10()) {
        if (TES_IsCellLoaded(tes_2, pParentCell, true)) {
            void* obj = TESObjectCELL_GetChildNode(pParentCell, ::TESObjectCELL::CN_LAND);
            BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData, obj);
            BSTTuple_void_void_bool_void_ptr cb;
            cb.First = &UpdateGrassVisibility;
            cb.Second = pParentCell;
            BSPreCulledObjects_AddVisibilityCallBackForObj(obj, &cb);
        }
    } else {
        uint32_t cullingID = IsFlag10() ? pParentCell->iFormID : iFormID;
        NiAVObject* landNode = pParentCell->GetLandNode();
        BSPreCulledObjects_UpdateIDto3DMap(cullingID, landNode);
        BSTTuple_void_void_bool_void_ptr cb;
        cb.First = &UpdateGrassVisibility;
        cb.Second = pParentCell;
        BSPreCulledObjects_AddVisibilityCallBackForID(cullingID, &cb);
    }

    hknpBSMaterialProperties* materialProperties = 0;
    if (abCreateHavokData) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* mem = router->heap->blockAlloc(sizeof(hknpBSMaterialProperties));
        materialProperties = mem ? new (mem) hknpBSMaterialProperties() : 0;
    }

    if (!pLoadedData->ppMesh[0]) {
        bool pbculled[4];
        memset(pbculled, 0, sizeof(pbculled));
        NiPoint2 landminmax = { FLT_MAX, -FLT_MAX };
        void* pquadstrips[4];
        uint16_t tagA[4][289];

        for (uint8_t quad = 0; quad < 4; ++quad) {
            NiAVObject* landNode = pParentCell->GetLandNode();
            pLoadedData->ppMesh[quad] = landNode ? landNode->m_kChildren_m_pBase[quad] : 0;
            if (pLoadedData->ppMesh[quad]) {
                pbculled[quad] = (pLoadedData->ppMesh[quad]->flags & 1) != 0;
                pLoadedData->ppMesh[quad]->SetAppCulled(true);
                TESObjectLAND_MakeLandTriStrips(this, quad);
                pquadstrips[quad] = pLoadedData->spGeom[quad];
                pLoadedData->ppMesh[quad]->VFunc208(false, pquadstrips[quad]);

                if (abCreateHavokData) {
                    for (uint16_t vert = 0; vert < 289; ++vert) {
                        void* ptex = TESObjectLAND_GetMainTexture_uchar(this, quad, vert);
                        uint32_t matId = 0;
                        if (ptex) {
                            matId = TESLandTexture_GetHavokMaterialType(ptex);
                        }
                        tagA[quad][vert] = bhkUtilFunctions_AddTagForMaterial(materialProperties, matId);
                    }
                }

                BSMultiBoundShape* quadShape = pLoadedData->ppMesh[quad]->multiBound->shape;
                NiPoint2 kminmax;
                TESObjectLAND_GetMinMaxBlockHeight(this, &kminmax, quad);
                quadShape->halfExtents.x = 1024.0f;
                float maxZ = kminmax.y;
                float minZ = kminmax.x;
                NiPoint3& quadHalfExtents = quadShape->halfExtents;
                quadHalfExtents = NiPoint3(quadHalfExtents.x, 1024.0f, (maxZ - minZ) * 0.5f);

                NiPoint3 kcenter = NiPoint3_ZERO;
                float baseX = static_cast<float>(GetCoordX() * 4096) + 1024.0f;
                kcenter.x = baseX + static_cast<float>((static_cast<int32_t>(quad) % 2) * 2048);
                float baseY = static_cast<float>(GetCoordY() * 4096) + 1024.0f;
                kcenter.y = baseY + static_cast<float>((quad >> 1) * 2048);
                kcenter.z = (maxZ + minZ) * 0.5f;
                quadShape->SetCenter(kcenter);

                if (landminmax.x > minZ) {
                    landminmax.x = minZ;
                }
                if (landminmax.y < maxZ) {
                    landminmax.y = maxZ;
                }
            }
        }

        NiAVObject* cellNode = TESObjectCELL_Get3D(pParentCell);
        NiAVObject* boundNode = cellNode->IsMultiBoundNode();
        if (boundNode) {
            BSMultiBoundShape* shape = boundNode->multiBound->shape;
            NiPoint2 lmx = landminmax;
            float maxZ = lmx.y + 4096.0f;
            NiPoint3& cellHalfExtents = shape->halfExtents;
            cellHalfExtents = NiPoint3(cellHalfExtents.x, shape->halfExtents.y, (maxZ - lmx.x) * 0.5f);
            NiPoint3 kcenter;
            kcenter.x = shape->center.x;
            kcenter.y = shape->center.y;
            kcenter.z = (lmx.x + maxZ) * 0.5f;
            shape->SetCenter(kcenter);
        }

        if (abCreateHavokData) {
            TESObjectLAND_CreateCellHfCollision(this, 0, &tagA[0][0], materialProperties, 0x484, false);
        }

        Data |= 8;

        for (uint32_t quad = 0; quad < 4; ++quad) {
            if (pLoadedData->ppMesh[quad] != 0) {
                NiAVObject* const& quadNode = pLoadedData->ppMesh[quad];
                quadNode->SetAppCulled(pbculled[quad]);
                NiUpdateData UpdateData;
                NiAVObject_Update(pLoadedData->ppMesh[quad], &UpdateData);
            }
        }
    }

    TESObjectLAND_UpdateCullState(this);

    if (abCreateHavokData) {
        materialProperties->RemoveReference();
    }

    allocScope.Leave();
}
}   // namespace ns_TESObjectLAND_Attach3D

// @f4 0x1403a2390  shared/tesforms/world/TESLand.cpp:4334
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_GetCoordData_NiPoint3 {
// Source: disassembly of 0x1403a2390; pdb_class TESObjectLAND, TESObjectLAND::LoadedLandData, OBJ_LAND, COORD_DATA,
// TESChildCell; pdb_function 0x1403a2390 (params cdata, coord, auiFlags; locals iy, ix, point); shared TESForm.h, NiPoint3.h.
#define NIPOINT3_SPECIAL_MEMBERS









class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        CHAR_NORM pNormals[4][289];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;
        NiPointer<BSTriShape> spGeom[4];
        NiPointer<BSTriShape> spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
        LoadedLandData* pNext;
    };

    // Q14: cell coordinates from the loaded data, else from the parent cell
    void GetCellXY(int& riX, int& riY) const
    {
        if (pLoadedData)
        {
            riX = pLoadedData->iCellX;
            riY = pLoadedData->iCellY;
        }
        else if (pParentCell)
        {
            pParentCell->GetDataXandY(riX, riY);
        }
        else
        {
            riY = 0;
            riX = 0;
        }
    }

    float GetWorldCellX() const;
    float GetWorldCellY() const;
    bool GetCoordData(COORD_DATA* cdata, const NiPoint3& coord, unsigned int auiFlags) const;

protected:
    void GetVertex(int iQuad, int iVert, NiPoint3& rPoint) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

// src: PC_PDB_2019 0x1403a2390
bool TESObjectLAND::GetCoordData(COORD_DATA* cdata, const NiPoint3& coord, unsigned int auiFlags) const
{
    int iy;
    int ix;
    int iBest = 0;
    NiPoint3 point;

    GetCellXY(ix, iy);

    float xorig = (float)ix * 4096.0f;
    float yorig = (float)iy * 4096.0f;

    if (!pLoadedData)
        return false;
    if (coord.x < xorig || coord.x > xorig + 4096.0f || coord.y < yorig || coord.y > yorig + 4096.0f)
        return false;

    cdata->Cellpoint.x = coord.x - xorig;
    cdata->Cellpoint.y = coord.y - yorig;
    cdata->Block.x = (int)(cdata->Cellpoint.x / 2048.0f);
    if (!((int)cdata->Cellpoint.x % 2048) && (int)cdata->Cellpoint.x)
        cdata->Block.x--;
    cdata->Block.y = (int)(cdata->Cellpoint.y / 2048.0f);
    if (!((int)cdata->Cellpoint.y % 2048) && (int)cdata->Cellpoint.y)
        cdata->Block.y--;
    cdata->iBlock = cdata->Block.x + cdata->Block.y * 2;

    if (auiFlags & 8)
        return true;

    float fBlockX = (float)(cdata->Block.x * 2048) + xorig;
    float fBlockY = (float)(cdata->Block.y * 2048) + yorig;
    cdata->Blockpoint.x = coord.x - fBlockX;
    cdata->Blockpoint.y = coord.y - fBlockY;

    NiPoint3 kOrigin(GetWorldCellX() + 2048.0f, GetWorldCellY() + 2048.0f, 0.0f);

    cdata->Tile.x = (int)(cdata->Blockpoint.x / 128.0f);
    if (!((int)cdata->Blockpoint.x % 128) && (int)cdata->Blockpoint.x)
        cdata->Tile.x--;
    cdata->Tile.y = (int)(cdata->Blockpoint.y / 128.0f);
    if (!((int)cdata->Blockpoint.y % 128) && (int)cdata->Blockpoint.y)
        cdata->Tile.y--;

    cdata->Tilepoint.x = coord.x - ((float)(cdata->Tile.x * 128) + fBlockX);
    cdata->Tilepoint.y = coord.y - ((float)(cdata->Tile.y * 128) + fBlockY);
    cdata->iShape = cdata->iBlock;

    if (!((cdata->Tile.x + cdata->Tile.y) % 2))
    {
        cdata->bTriright = false;
        cdata->iTrivertidx[1] = cdata->Tile.y * 17 + cdata->Tile.x;
        cdata->iTrivertidx[2] = cdata->Tile.y * 17 + cdata->Tile.x + 18;
        if (cdata->Tilepoint.x > cdata->Tilepoint.y)
        {
            cdata->iTrivertidx[0] = cdata->Tile.y * 17 + cdata->Tile.x + 1;
            cdata->bTriupper = false;
        }
        else
        {
            cdata->iTrivertidx[0] = (cdata->Tile.y + 1) * 17 + cdata->Tile.x;
            cdata->bTriupper = true;
        }
    }
    else
    {
        cdata->bTriright = true;
        cdata->iTrivertidx[1] = cdata->Tile.y * 17 + cdata->Tile.x + 1;
        cdata->iTrivertidx[2] = (cdata->Tile.y + 1) * 17 + cdata->Tile.x;
        if (cdata->Tilepoint.x + cdata->Tilepoint.y > 128.0f)
        {
            cdata->iTrivertidx[0] = cdata->Tile.y * 17 + cdata->Tile.x + 18;
            cdata->bTriupper = true;
        }
        else
        {
            cdata->iTrivertidx[0] = cdata->Tile.y * 17 + cdata->Tile.x;
            cdata->bTriupper = false;
        }
    }

    if (auiFlags & 4)
    {
        if (!((int)coord.x % 128) && !((int)coord.y % 128))
        {
            cdata->iVertidx = ((int)cdata->Blockpoint.y / 128) * 17 + (int)cdata->Blockpoint.x / 128;
        }
        else
        {
            float fBest = 3.402823466e+38f;
            float fY = coord.y - kOrigin.y;
            float fX = coord.x - kOrigin.x;
            for (int i = 0; i < 3; ++i)
            {
                GetVertex(cdata->iBlock, cdata->iTrivertidx[i], point);
                float distance = (point.x - fX) * (point.x - fX) + (point.y - fY) * (point.y - fY);
                if (distance < fBest)
                {
                    fBest = distance;
                    iBest = i;
                }
            }
            cdata->iVertidx = cdata->iTrivertidx[iBest];
        }
    }
    else
    {
        cdata->iVertidx = cdata->iTrivertidx[0];
    }

    if (auiFlags & 3)
    {
        GetVertex(cdata->iBlock, cdata->iVertidx, point);
        if (auiFlags & 2)
        {
            NiPoint3 kVert(point.x + kOrigin.x, point.y + kOrigin.y, point.z);
            NiPoint3& rVert = cdata->Vertcoord;
            // Q14: height first, then x and y, all through the one reference
            rVert.z = kVert.z;
            rVert.x = kVert.x;
            rVert.y = kVert.y;
            return GetCoordData(cdata, rVert, auiFlags & ~2);
        }
        cdata->Vertcoord.x = GetWorldCellX() + point.x + 2048.0f;
        cdata->Vertcoord.y = GetWorldCellY() + point.y + 2048.0f;
    }
    return true;
}
}   // namespace ns_TESObjectLAND_GetCoordData_NiPoint3
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1403a3ab0  shared/tesforms/world/TESLand.cpp:5237
namespace ns_TESObjectLAND_GetMinMaxBlockHeight {

class TESWorldSpace
{
public:
    float GetDefaultLandHeight() throw();
};

class TESObjectCELL
{
public:
    char pad00[0x40];
    uint32_t flags;                     // 0x40
    char pad44[0xc8 - 0x44];
    TESWorldSpace* pWorldSpace;         // 0xc8
};

class LoadedLandData
{
public:
    char pad00[0x20];
    float fHeights[16 * 0x121];         // 0x20
    char pad_after[0x6568 - 0x20 - 16 * 0x121 * 4];
    float fBaseHeight;                      // 0x6568
};

extern const float real_c5000000;

class TESObjectLAND
{
public:
    NiPoint2 GetMinMaxBlockHeight(int iblock);

    char pad00[0x30];
    TESObjectCELL* pParentCell;         // 0x30
    char pad38[0x40 - 0x38];
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x1403a3ab0
NiPoint2 TESObjectLAND::GetMinMaxBlockHeight(int iblock)
{
    NiPoint2 result;
    result.x = 3.402823466e+38f;
    result.y = -3.402823466e+38f;
    if (iblock < 16)
    {
        for (int64_t i = 0; i < 0x121; ++i)
        {
            float fHeight;
            LoadedLandData* pData = pLoadedData;
            if (!pData)
            {
                fHeight = real_c5000000;
                TESObjectCELL* pCell = pParentCell;
                if (pCell && !(pCell->flags & 1) && pCell->pWorldSpace)
                    fHeight = pCell->pWorldSpace->GetDefaultLandHeight();
            }
            else
            {
                fHeight = pData->fHeights[iblock * 0x121 + i] + pData->fBaseHeight;
            }
            if (result.x > fHeight)
                result.x = fHeight;
            if (fHeight > result.y)
                result.y = fHeight;
        }
    }
    return result;
}
}   // namespace ns_TESObjectLAND_GetMinMaxBlockHeight

// @f4 0x1403a3b70  shared/tesforms/world/TESLand.cpp:5263
namespace ns_TESObjectLAND_GetMinMaxLandHeight {
struct NiPoint2 {
    float x;
    float y;
};

struct TESObjectLAND_LoadedLandData {
    uint8_t unk00[0x63b8];
    NiPoint2 HeightExtents;
};

struct Child {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* unkc8;
};

struct TESObjectLAND {
    uint8_t unk00[0x28];
    uint8_t flags;
    uint8_t unk29[7];
    Child* pParentCell;
    uint8_t unk38[8];
    TESObjectLAND_LoadedLandData* pLoadedData;
};

extern float real_c5000000;

void TESObjectLAND_GetMinMaxBlockHeight(TESObjectLAND* obj, NiPoint2* out, int index);
float TESWorldSpace_GetDefaultLandHeight(void* arg);

NiPoint2* TESObjectLAND_GetMinMaxLandHeight(TESObjectLAND* obj, NiPoint2* out)
{
    if (!obj->pLoadedData)
    {
        out->x = 3.4028234663852886e38f;
        out->y = -3.4028234663852886e38f;
        return out;
    }
    if (FLT_MAX == obj->pLoadedData->HeightExtents.x || -FLT_MAX == obj->pLoadedData->HeightExtents.y)
    {
        if (obj->flags & 1)
        {
            for (int i = 0; i < 4; ++i)
            {
                NiPoint2 local;
                TESObjectLAND_GetMinMaxBlockHeight(obj, &local, i);
                if (local.x < obj->pLoadedData->HeightExtents.x)
                    obj->pLoadedData->HeightExtents.x = local.x;
                if (local.y > obj->pLoadedData->HeightExtents.y)
                    obj->pLoadedData->HeightExtents.y = local.y;
            }
        }
        else
        {
            float first = real_c5000000;
            Child* firstChild = obj->pParentCell;
            if (firstChild && !(firstChild->flags & 1) && firstChild->unkc8)
                first = TESWorldSpace_GetDefaultLandHeight(firstChild->unkc8);
            float second = real_c5000000;
            Child* secondChild = obj->pParentCell;
            if (secondChild && !(secondChild->flags & 1) && secondChild->unkc8)
                second = TESWorldSpace_GetDefaultLandHeight(secondChild->unkc8);
            NiPoint2 local;
            local.y = first;
            local.x = second;
            obj->pLoadedData->HeightExtents = local;
        }
    }
    *out = obj->pLoadedData->HeightExtents;
    return out;
}
}   // namespace ns_TESObjectLAND_GetMinMaxLandHeight

// @f4 0x1403a4750  shared/tesforms/world/TESLand.cpp:5013
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_GetLandData {
// Samples the land at a point: interpolated height, vertex normal, face normal and vertex colour.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class TESWorldSpace
{
public:
    float GetDefaultLandHeight();
};

class TESObjectCELL
{
public:
    int GetDataX() const;
    int GetDataY() const;

    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    unsigned char cCellFlags;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    uint64_t uiUnknown90;
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    uint64_t uiUnknownC0;
    TESWorldSpace* pWorldSpace;
};

extern float pXOffsetBLOCK[4];
extern float pYOffsetBLOCK[4];






extern NiColorA NiColorA_WHITE;

class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        NiNode* ppMesh[4];
        float pfHeights[4][289];
        unsigned char pPercentArrays[4][289][12];
        unsigned char pColors[4][289][3];
        signed char pNormals[4][289][3];
        BSTArray<hkRefPtr<const hknpShape>, BSTArrayHeapAllocator> SaveLoadHfDataA;
        NiPointer<BSTriShape> spGeom[4];
        NiPointer<BSTriShape> spBorder;
        NiPoint2 HeightExtents;
        TESLandTexture* pDefQuadTexture[4];
        TESLandTexture* pQuadTextureArray[4][12];
        int iCellX;
        int iCellY;
        float fBaseHeight;
    };

    void GetLandData(const COORD_DATA& arData, float& arHeight, NiPoint3& arLandNormal, NiPoint3& arFaceNormal, NiColorA& arLandColor) const;
    void GetColorA(int aiBlock, int aiVertidx, NiColorA& arColor) const;

    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }

    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }

    // World position of the south-west corner of the cell.
    void GetCellOrigin(NiPoint2& arPoint) const
    {
        arPoint.x = (float)(GetCellX() << 12);
        arPoint.y = (float)(GetCellY() << 12);
    }

    // World position of a height vertex: cell corner, quadrant offset, then 128 units per row and column.
    void GetWorldPoint(int aiBlock, int aiVertidx, NiPoint2& arPoint) const
    {
        GetCellOrigin(arPoint);
        arPoint.x += (float)((aiBlock & 1) << 11);
        arPoint.y += (float)((aiBlock & 2) << 10);
        arPoint.x += (float)(((unsigned int)aiVertidx % 17) << 7);
        arPoint.y += (float)(((unsigned int)aiVertidx / 17) << 7);
    }

protected:
    void GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const;
    void GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

void TESObjectLAND::GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const
{
    if (!pLoadedData)
    {
        float fHeight = -2048.0f;
        if (pParentCell && !(pParentCell->cCellFlags & 1) && pParentCell->pWorldSpace)
            fHeight = pParentCell->pWorldSpace->GetDefaultLandHeight();
        arVertex.x = 0.0f;
        arVertex.y = 0.0f;
        arVertex.z = fHeight;
    }
    else
    {
        arVertex.x = (float)(aiVertidx % 17 * 128) + pXOffsetBLOCK[aiBlock];
        arVertex.y = (float)(aiVertidx / 17 * 128) + pYOffsetBLOCK[aiBlock];
        arVertex.z = pLoadedData->pfHeights[aiBlock][aiVertidx];
        arVertex.z += pLoadedData->fBaseHeight;
    }
}

void TESObjectLAND::GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const
{
    if (!pLoadedData)
    {
        arNormal.x = 0.0f;
        arNormal.y = 0.0f;
        arNormal.z = 1.0f;
    }
    else
    {
        arNormal.x = pLoadedData->pNormals[aiBlock][aiVertidx][0] / 127.0f;
        arNormal.y = pLoadedData->pNormals[aiBlock][aiVertidx][1] / 127.0f;
        arNormal.z = pLoadedData->pNormals[aiBlock][aiVertidx][2] / 127.0f;
        arNormal.Unitize();
    }
}

// src: PC_PDB_2019 0x1403a4750
void TESObjectLAND::GetLandData(const COORD_DATA& arData, float& arHeight, NiPoint3& arLandNormal, NiPoint3& arFaceNormal, NiColorA& arLandColor) const
{
    if (!pLoadedData)
    {
        arHeight = 0.0f;
        arLandNormal = NiPoint3::ZERO;
        arFaceNormal = NiPoint3::ZERO;
        arLandColor = NiColorA_WHITE;
        return;
    }

    NiPoint3 v0;
    NiPoint3 shiftedvert;
    NiPoint3 vert0;
    NiPoint3 vert2;
    NiPoint3 vert1;
    GetVertex(arData.iBlock, arData.iTrivertidx[0], vert0);
    GetVertex(arData.iBlock, arData.iTrivertidx[1], vert1);
    GetVertex(arData.iBlock, arData.iTrivertidx[2], vert2);

    if (!arData.bTriright)
    {
        float fSlopeX = (vert0.z - vert1.z) / 128.0f;
        float fSlopeY = (vert2.z - vert0.z) / 128.0f;
        if (!arData.bTriupper)
            arHeight = vert1.z + fSlopeX * arData.Tilepoint.x + fSlopeY * arData.Tilepoint.y;
        else
            arHeight = vert1.z + fSlopeX * arData.Tilepoint.y + fSlopeY * arData.Tilepoint.x;
    }
    else
    {
        if (arData.bTriupper)
            arHeight = vert0.z - ((128.0f - arData.Tilepoint.x) * ((vert0.z - vert2.z) / 128.0f) + (128.0f - arData.Tilepoint.y) * ((vert0.z - vert1.z) / 128.0f));
        else
            arHeight = vert0.z + (vert1.z - vert0.z) / 128.0f * arData.Tilepoint.x + (vert2.z - vert0.z) / 128.0f * arData.Tilepoint.y;
    }

    NiPoint2 kWorld;
    GetWorldPoint(arData.iBlock, arData.iVertidx, kWorld);

    GetVertex(arData.iBlock, arData.iVertidx, v0);
    // The game adds to shiftedvert without setting it first; the sums start from whatever the stack holds.
    shiftedvert.x += (float)(GetCellX() << 12) + v0.x + 2048.0f;
    shiftedvert.y += (float)(GetCellY() << 12) + v0.y + 2048.0f;

    if (shiftedvert.x == kWorld.x && shiftedvert.y == kWorld.y)
    {
        GetNormal(arData.iBlock, arData.iVertidx, arLandNormal);
        arFaceNormal = arLandNormal;
    }
    else
    {
        float fpx = fmodf(kWorld.x, 128.0f) / 128.0f;
        float fWeightY = fmodf(kWorld.y, 128.0f) / 128.0f;
        NiPoint3 n = NiPoint3::UNIT_Z;

        NiPoint3 n0;
        NiPoint3 normal1;
        NiPoint3 n2;
        GetNormal(arData.iBlock, arData.iTrivertidx[0], n0);
        GetNormal(arData.iBlock, arData.iTrivertidx[1], normal1);
        GetNormal(arData.iBlock, arData.iTrivertidx[2], n2);

        if (!arData.bTriright && !arData.bTriupper)
            n = ((1.0f - fpx) * normal1 + n0 * fpx) * (1.0f - fWeightY) + n2 * fWeightY;
        if (!arData.bTriright && arData.bTriupper)
            n = ((1.0f - fpx) * n0 + n2 * fpx) * fWeightY + (1.0f - fWeightY) * normal1;
        if (arData.bTriright && !arData.bTriupper)
            n = (1.0f - fWeightY) * ((1.0f - fpx) * n0 + normal1 * fpx) + n2 * fWeightY;
        if (arData.bTriright && arData.bTriupper)
            n = (n2 * (1.0f - fpx) + n0 * fpx) * fWeightY + (1.0f - fWeightY) * normal1;
        arLandNormal = n;
        arLandNormal.Unitize();

        NiPoint3 kEdge1 = vert0 - vert1;
        NiPoint3 kEdge2 = vert0 - vert2;
        if ((arData.bTriright && !arData.bTriupper) || (!arData.bTriright && arData.bTriupper))
            arFaceNormal = kEdge1.UnitCross(kEdge2);
        else
            arFaceNormal = kEdge2.UnitCross(kEdge1);
    }

    GetColorA(arData.iBlock, arData.iVertidx, arLandColor);
}
}   // namespace ns_TESObjectLAND_GetLandData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1403a53c0  shared/tesforms/world/TESLand.cpp:4744
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectLAND_GetLandNormal_COORD_DATA {
// Finds the land normal at a point: the stored vertex normal when the point is a vertex, otherwise the blend of the
// triangle's three vertex normals, and the triangle's face normal.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS







class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    struct LoadedLandData
    {
        void* ppMesh[4];                          // 0x0000 (element type not known)
        float pfHeights[4][289];                  // 0x0020
        unsigned char unknown1230[0x4860 - 0x1230];
        unsigned char pColors[4][289][3];        // 0x4860
        signed char cNormals[4][289][3];         // 0x55ec
        unsigned char unknown6378[0x6560 - 0x6378];
        int iCellX;                              // 0x6560
        int iCellY;                              // 0x6564
        float fBaseHeight;                       // 0x6568
    };

    bool GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal);

    // Use the loaded cell coordinates when available, falling back to the parent cell.
    int GetCellX() const
    {
        if (pLoadedData)
            return pLoadedData->iCellX;
        if (pParentCell)
            return pParentCell->GetDataX();
        return 0;
    }

    int GetCellY() const
    {
        if (pLoadedData)
            return pLoadedData->iCellY;
        if (pParentCell)
            return pParentCell->GetDataY();
        return 0;
    }

protected:
    void GetVertex(int aiBlock, int aiVertidx, NiPoint3& arVertex) const;
    void GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const;

public:
    OBJ_LAND Data;
    TESObjectCELL* pParentCell;
    NiPointer<QueuedFile> spQueuedTextures;
    LoadedLandData* pLoadedData;
};

static_assert(sizeof(TESObjectLAND) == 0x48, "TESObjectLAND layout");
static_assert(sizeof(COORD_DATA) == 0x50, "COORD_DATA layout");
static_assert(offsetof(TESObjectLAND::LoadedLandData, cNormals) == 0x55ec, "land normal data");

// Decode the signed normal components and default to straight up for unloaded land.
void TESObjectLAND::GetNormal(int aiBlock, int aiVertidx, NiPoint3& arNormal) const
{
    if (!pLoadedData)
    {
        arNormal.x = 0.0f;
        arNormal.y = 0.0f;
        arNormal.z = 1.0f;
    }
    else
    {
        arNormal.x = pLoadedData->cNormals[aiBlock][aiVertidx][0] / 127.0f;
        arNormal.y = pLoadedData->cNormals[aiBlock][aiVertidx][1] / 127.0f;
        arNormal.z = pLoadedData->cNormals[aiBlock][aiVertidx][2] / 127.0f;
        arNormal.Unitize();
    }
}

// src: PC_PDB_2019 0x1403a53c0
bool TESObjectLAND::GetLandNormal(const COORD_DATA& cdata, NiPoint3& aNormal, NiPoint3& aFaceNormal)
{
    const int iVertidx = cdata.iVertidx;
    const int iBlock = cdata.iBlock;
    NiPoint2 kPos;
    kPos.x = (float)(GetCellX() * 4096);
    kPos.y = (float)(GetCellY() * 4096);
    kPos.x += (float)((iBlock & 1) << 11);
    kPos.y += (float)((iBlock & 2) << 10);
    kPos.x += (float)(((unsigned int)iVertidx % 17) << 7);
    kPos.y += (float)(((unsigned int)iVertidx / 17) << 7);

    // A vertex hit supplies both normals directly.
    {
        NiPoint3 v0;
        GetVertex(cdata.iBlock, cdata.iVertidx, v0);
        NiPoint3 center;
        center = NiPoint3((float)(GetCellX() * 4096) + 2048.0f, (float)(GetCellY() * 4096) + 2048.0f, 0.0f);
        const NiPoint3& kWorldVertex = v0 + center;
        if (kWorldVertex.x == kPos.x && kWorldVertex.y == kPos.y)
        {
            GetNormal(cdata.iBlock, cdata.iVertidx, aNormal);
            aFaceNormal = aNormal;
            return true;
        }
    }

    float fpx = fmodf(kPos.x, 128.0f) / 128.0f;
    float fWeightY = fmodf(kPos.y, 128.0f) / 128.0f;
    NiPoint3 n = NiPoint3::UNIT_Z;

    NiPoint3 n0;
    NiPoint3 normal1;
    NiPoint3 normal2;
    GetNormal(cdata.iBlock, cdata.iTrivertidx[0], n0);
    GetNormal(cdata.iBlock, cdata.iTrivertidx[1], normal1);
    GetNormal(cdata.iBlock, cdata.iTrivertidx[2], normal2);

    if (!cdata.bTriright && !cdata.bTriupper)
    {
        n = normal2 * fWeightY;
        n = n + (normal1 * (1.0f - fpx) + n0 * fpx) * (1.0f - fWeightY);
    }
    if (!cdata.bTriright && cdata.bTriupper)
    {
        n = (n0 * (1.0f - fpx) + normal2 * fpx) * fWeightY + (1.0f - fWeightY) * normal1;
    }
    if (cdata.bTriright && !cdata.bTriupper)
    {
        n = (n0 * (1.0f - fpx) + normal1 * fpx) * (1.0f - fWeightY) + fWeightY * normal2;
    }
    if (cdata.bTriright && cdata.bTriupper)
    {
        n = (normal2 * (1.0f - fpx) + n0 * fpx) * fWeightY + (1.0f - fWeightY) * normal1;
    }
    aNormal = n;
    aNormal.Unitize();

    NiPoint3 kEdge1;
    {
        NiPoint3 v1a;
        NiPoint3 v1b;
        GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v1a);
        GetVertex(cdata.iBlock, cdata.iTrivertidx[1], v1b);
        kEdge1 = v1a - v1b;
    }
    NiPoint3 kEdge2;
    {
        NiPoint3 v2a;
        NiPoint3 v2b;
        GetVertex(cdata.iBlock, cdata.iTrivertidx[0], v2a);
        GetVertex(cdata.iBlock, cdata.iTrivertidx[2], v2b);
        kEdge2 = v2a - v2b;
    }
    // The winding depends on the orientation of the triangle.
    if ((cdata.bTriright && !cdata.bTriupper) || (!cdata.bTriright && cdata.bTriupper))
    {
        aFaceNormal = kEdge1.UnitCross(kEdge2);
        return true;
    }
    else
    {
        aFaceNormal = kEdge2.UnitCross(kEdge1);
    }
    return true;
}
}   // namespace ns_TESObjectLAND_GetLandNormal_COORD_DATA
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
