// Functions of shared/tesforms/world/TESLand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x14039ddc0
namespace ns_TESObjectLAND_AdjustTextureArrays {
class TESGrass;
class TESLandTexture {
public:
    BSSimpleList<TESGrass*>* GetGrassList();
};
class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment);
    void Deallocate(void* block);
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
    for (unsigned char block = 0; block < numBlocks; ++block) {
        for (unsigned short tex = 0; tex < layersPerBlock; ++tex) {
            if (pLoadedData->pQuadTextureArray[block][tex]) {
                float total = 0.0f;
                if (block < numBlocks && tex < layersPerBlock && pLoadedData) {
                    for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex)
                        total += GetTexturePercent(block, vertex, tex);
                }
                const float meanCoverage = total * inverseVertexCount;
                if (meanCoverage < minimumCoverage)
                    pLoadedData->pQuadTextureArray[block][tex] = 0;
            }
        }
        unsigned short count = layersPerBlock;
        for (unsigned short tex = 0; tex < count; ++tex) {
            while (!pLoadedData->pQuadTextureArray[block][tex] && tex < count) {
                RemoveTextureFromArrays(block, tex, pLoadedData, true);
                --count;
            }
        }
        MemoryManager* memory = MemoryManager::GetSingleton();
        const size_t textureSlots = count + 1;
        const size_t bytes = textureSlots * sizeof(float);
        float* usage = static_cast<float*>(memory->GetThreadScrapHeap()->Allocate(bytes, 8));
        memset(usage, 0, bytes);
        for (unsigned short vertex = 0; vertex < verticesPerBlock; ++vertex) {
            float sum = 0.0f;
            for (unsigned short tex = 0; tex < count; ++tex) {
                float percent = GetTexturePercent(block, vertex, tex);
                usage[tex] += percent;
                sum += percent;
            }
            if (sum < 1.0f) {
                const float defaultPercent = 1.0f - sum;
                usage[count] += defaultPercent;
            }
        }
        const unsigned short noTexture = 0xffff;
        unsigned short best = noTexture;
        TESLandTexture* texture = block < numBlocks && pLoadedData ? pLoadedData->pDefQuadTexture[block] : 0;
        BSSimpleList<TESGrass*>* grass = texture ? texture->GetGrassList() : 0;
        float bestScore = usage[count];
        const float defaultMean = bestScore * inverseVertexCount;
        if (defaultMean < minimumCoverage) bestScore = unusedDefault;
        else {
            bool defaultHasGrass = grass && grass->m_item;
            bestScore -= defaultHasGrass ? grassPenalty : 0.0f;
        }
        for (unsigned short tex = 0; tex < count; ++tex) {
            TESLandTexture* layer = block < numBlocks && tex < layersPerBlock && pLoadedData ? pLoadedData->pQuadTextureArray[block][tex] : 0;
            BSSimpleList<TESGrass*>* layerGrass = layer ? layer->GetGrassList() : 0;
            const bool layerHasGrass = layerGrass && layerGrass->m_item;
            const float penalty = layerHasGrass ? grassPenalty : 0.0f;
            float score = usage[tex] - penalty;
            if (score > bestScore) {
                bestScore = score;
                best = tex;
            }
        }
        if (best != noTexture) SetNewDefaultTexture(block, best);
        MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(usage);
    }
}
}   // namespace ns_TESObjectLAND_AdjustTextureArrays

// @f4 0x14039e290
namespace ns_TESObjectLAND_SetNewDefaultTexture {
class TESLandTexture;
class TESObjectCELL;

// src: PC_PDB_2019 (TESChildCell: an interface with a vtable, 8 bytes)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 (TESObjectLAND : TESForm, TESChildCell; 0x48 bytes)
class TESObjectLAND : public TESForm, public TESChildCell
{
public:
    // src: reasoned layout of the loaded data (only the quad texture tables and the per-vertex alphas are used here)
    struct LoadedLandData
    {
        unsigned char ucPad0000[0x1230];
        unsigned char ucQuadTextureAlpha[4][289][12];     // 0x1230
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
            fAlpha = pLoadedData->ucQuadTextureAlpha[acBlock][asVertex][asTexture] * (1.0f / 255.0f);
        return fAlpha;
    }

    unsigned char Data[8];          // 0x28 OBJ_LAND (not used here)
    TESObjectCELL* pParentCell;     // 0x30
    void* spQueuedTextures;         // 0x38 NiPointer<QueuedFile> (not used here)
    LoadedLandData* pLoadedData;    // 0x40
};

// src: PC_PDB_2019 0x14039e290
void TESObjectLAND::SetNewDefaultTexture(unsigned char acBlock, unsigned short asNewDefaultIndex)
{
    if (acBlock < 4 && asNewDefaultIndex < 12 && pLoadedData)
    {
        TESLandTexture* pOldDefault = pLoadedData->pDefQuadTexture[acBlock];
        pLoadedData->pDefQuadTexture[acBlock] = pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex];
        pLoadedData->pQuadTextureArray[acBlock][asNewDefaultIndex] = pOldDefault;
        for (unsigned short i = 0; i < 289; ++i)
        {
            float fTotal = 0.0f;
            for (unsigned short j = 0; j < 12; ++j)
                fTotal += GetQuadTextureAlpha(acBlock, i, j);
            float fNewAlpha = 1.0f - fTotal;
            if (fNewAlpha < 0.0f)
                fNewAlpha = 0.0f;
            pLoadedData->ucQuadTextureAlpha[acBlock][i][asNewDefaultIndex] = (unsigned char)(fNewAlpha * 255.0f);
        }
    }
}
}   // namespace ns_TESObjectLAND_SetNewDefaultTexture

// @f4 0x1403a18f0
namespace ns_TESObjectLAND_Attach3D {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t tlsIndex);

extern __declspec(thread) int32_t etMemContextS_2;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3& operator=(const NiPoint3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

extern void* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_31;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern NiPoint3 NiPoint3_ZERO_2;
extern void UpdateGrassVisibility();

struct TESObjectLAND;
struct TESObjectCELL;
struct NiAVObject;
struct hknpBSMaterialProperties;

struct HeightBounds {
    float minZ;
    float maxZ;
};

struct NiUpdateData {
    float time;
    uint32_t pad04;
    void* camera;
    uint32_t flags10;
    uint32_t flags14;
    uint32_t flags18;

    NiUpdateData() : time(0.0f), camera(0), flags10(0), flags14(0), flags18(0) {}
};

struct LandCallback {
    void (*callback)();
    TESObjectCELL* cell;
};

extern bool TES_IsCellLoaded(void* manager, TESObjectCELL* cell, bool flag);
extern void* TESObjectCELL_GetChildNode(TESObjectCELL* cell, uint32_t index);
extern bool TESForm_IsCreated(TESObjectLAND* land);
extern void* TESObjectLAND_GetMainTexture_u_char_u_short(TESObjectLAND* land, uint8_t quad, uint16_t vert);
extern void TESObjectLAND_UpdateCullState(TESObjectLAND* land);
extern void TESObjectLAND_GetMinMaxBlockHeight(TESObjectLAND* land, HeightBounds* outBounds, uint32_t quad);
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
extern void BSPreCulledObjects_AddVisibilityCallBackForID(uint32_t formId, const LandCallback* cb);
extern void BSPreCulledObjects_AddVisibilityCallBackForObj(void* obj, const LandCallback* cb);

struct AllocContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave() {
        etMemContextS_2 = previous;
    }
};

struct hkMemoryAllocator {
    virtual void VFunc00() = 0;
    virtual void* BlockAlloc(int32_t numBytes) = 0;
};

struct hkMemoryRouter {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* heap;
};

struct hkReferencedObject {
    virtual void VFunc00() {}
    virtual void VFunc08() {}
    virtual void VFunc10() {}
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
    hkArrayBase materials;

    hknpBSMaterialProperties() {}
};

struct BSMultiBoundShape {
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc98() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc178() = 0;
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
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc30() = 0;
    virtual NiAVObject* GetMultiBoundNode() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc98() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD8() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc160() = 0;
    virtual void SetAppCulled(bool culled) = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E8() = 0;
    virtual void VFunc1F0() = 0;
    virtual void VFunc1F8() = 0;
    virtual void VFunc200() = 0;
    virtual void VFunc208(bool flag, void* shape) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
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
    uint64_t unk100;
    uint8_t flags;
    uint8_t pad109;
    uint16_t pad10A;
    uint32_t pad10C;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    NiAVObject** children;
    uint16_t maxChildren;
    uint16_t numChildren;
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
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formId;

    NiAVObject* GetLandNode() {
        NiAVObject* cellNode = TESObjectCELL_Get3D(this);
        if (cellNode && 2 < cellNode->numChildren) {
            return cellNode->children[2];
        }
        return 0;
    }
};

struct LoadedLandData {
    NiAVObject* quadNodes[4];          // +0x0000
    NiPoint3 vertexPositions[4][289];  // +0x0020 .. +0x364F
    uint8_t vertexNormals[4][289][3];  // +0x3650 .. +0x43DB
    uint8_t vertexColors[4][289][3];   // +0x43DC .. +0x5167
    float vertexHeights[4][289];       // +0x5168 .. +0x6377
    uint64_t unk6378;
    uint64_t unk6380;
    uint64_t unk6388;
    void* quadShapes[4];               // +0x6390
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
    int32_t coordX;                    // +0x6560
    int32_t coordY;                    // +0x6564
};

struct TESObjectLAND {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formId;             // +0x14
    uint64_t unk18;
    uint64_t unk20;
    uint32_t landFlags;          // +0x28
    uint32_t pad2C;
    TESObjectCELL* parentCell;   // +0x30
    uint64_t unk38;
    LoadedLandData* loadedData;  // +0x40

    bool IsFlag10() const {
        return ((landFlags >> 10) & 1) != 0;
    }

    int32_t GetCoordX() const {
        if (loadedData) {
            return loadedData->coordX;
        }
        return parentCell ? TESObjectCELL_GetDataX(parentCell) : 0;
    }

    int32_t GetCoordY() const {
        if (loadedData) {
            return loadedData->coordY;
        }
        return parentCell ? TESObjectCELL_GetDataY(parentCell) : 0;
    }

    void Attach3D(bool createPhysics);
};

void TESObjectLAND::Attach3D(bool createPhysics) {
    if (!loadedData) {
        return;
    }

    AllocContextScope allocScope;
    allocScope.Enter(0x69);

    if (!parentCell || !TESObjectCELL_Get3D(parentCell)) {
        allocScope.Leave();
        return;
    }

    if (TESForm_IsCreated(this) && !IsFlag10()) {
        if (TES_IsCellLoaded(tes_2, parentCell, true)) {
            void* obj = TESObjectCELL_GetChildNode(parentCell, 2);
            BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject(BSTSingletonSDMBase_pinstanceS_31, obj);
            LandCallback cb;
            cb.callback = &UpdateGrassVisibility;
            cb.cell = parentCell;
            BSPreCulledObjects_AddVisibilityCallBackForObj(obj, &cb);
        }
    } else {
        uint32_t targetId = IsFlag10() ? parentCell->formId : formId;
        NiAVObject* landNode = parentCell->GetLandNode();
        BSPreCulledObjects_UpdateIDto3DMap(targetId, landNode);
        LandCallback cb;
        cb.callback = &UpdateGrassVisibility;
        cb.cell = parentCell;
        BSPreCulledObjects_AddVisibilityCallBackForID(targetId, &cb);
    }

    hknpBSMaterialProperties* materialProperties = 0;
    if (createPhysics) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* mem = router->heap->BlockAlloc(sizeof(hknpBSMaterialProperties));
        materialProperties = mem ? new (mem) hknpBSMaterialProperties() : 0;
    }

    if (!loadedData->quadNodes[0]) {
        bool savedAppCulled[4];
        memset(savedAppCulled, 0, sizeof(savedAppCulled));
        HeightBounds totalBounds = { FLT_MAX, -FLT_MAX };
        void* quadShapes[4];
        uint16_t materialIds[4][289];

        for (uint8_t quad = 0; quad < 4; ++quad) {
            NiAVObject* landNode = parentCell->GetLandNode();
            loadedData->quadNodes[quad] = landNode ? landNode->children[quad] : 0;
            if (loadedData->quadNodes[quad]) {
                savedAppCulled[quad] = (loadedData->quadNodes[quad]->flags & 1) != 0;
                loadedData->quadNodes[quad]->SetAppCulled(true);
                TESObjectLAND_MakeLandTriStrips(this, quad);
                quadShapes[quad] = loadedData->quadShapes[quad];
                loadedData->quadNodes[quad]->VFunc208(false, quadShapes[quad]);

                if (createPhysics) {
                    for (uint16_t vert = 0; vert < 289; ++vert) {
                        void* texSet = TESObjectLAND_GetMainTexture_u_char_u_short(this, quad, vert);
                        uint32_t matId = 0;
                        if (texSet) {
                            matId = TESLandTexture_GetHavokMaterialType(texSet);
                        }
                        materialIds[quad][vert] = bhkUtilFunctions_AddTagForMaterial(materialProperties, matId);
                    }
                }

                BSMultiBoundShape* quadShape = loadedData->quadNodes[quad]->multiBound->shape;
                HeightBounds quadBounds;
                TESObjectLAND_GetMinMaxBlockHeight(this, &quadBounds, quad);
                quadShape->halfExtents.x = 1024.0f;
                float maxZ = quadBounds.maxZ;
                float minZ = quadBounds.minZ;
                NiPoint3& quadHalfExtents = quadShape->halfExtents;
                quadHalfExtents = NiPoint3(quadHalfExtents.x, 1024.0f, (maxZ - minZ) * 0.5f);

                NiPoint3 center = NiPoint3_ZERO_2;
                float baseX = static_cast<float>(GetCoordX() * 4096) + 1024.0f;
                center.x = baseX + static_cast<float>((static_cast<int32_t>(quad) % 2) * 2048);
                float baseY = static_cast<float>(GetCoordY() * 4096) + 1024.0f;
                center.y = baseY + static_cast<float>((quad >> 1) * 2048);
                center.z = (maxZ + minZ) * 0.5f;
                quadShape->SetCenter(center);

                if (totalBounds.minZ > minZ) {
                    totalBounds.minZ = minZ;
                }
                if (totalBounds.maxZ < maxZ) {
                    totalBounds.maxZ = maxZ;
                }
            }
        }

        NiAVObject* cellNode = TESObjectCELL_Get3D(parentCell);
        NiAVObject* boundNode = cellNode->GetMultiBoundNode();
        if (boundNode) {
            BSMultiBoundShape* shape = boundNode->multiBound->shape;
            HeightBounds cellBounds = totalBounds;
            float maxZ = cellBounds.maxZ + 4096.0f;
            NiPoint3& cellHalfExtents = shape->halfExtents;
            cellHalfExtents = NiPoint3(cellHalfExtents.x, shape->halfExtents.y, (maxZ - cellBounds.minZ) * 0.5f);
            NiPoint3 center;
            center.x = shape->center.x;
            center.y = shape->center.y;
            center.z = (cellBounds.minZ + maxZ) * 0.5f;
            shape->SetCenter(center);
        }

        if (createPhysics) {
            TESObjectLAND_CreateCellHfCollision(this, 0, &materialIds[0][0], materialProperties, 0x484, false);
        }

        landFlags |= 8;

        for (uint32_t quad = 0; quad < 4; ++quad) {
            if (loadedData->quadNodes[quad] != 0) {
                NiAVObject* const& quadNode = loadedData->quadNodes[quad];
                quadNode->SetAppCulled(savedAppCulled[quad]);
                NiUpdateData updateData;
                NiAVObject_Update(loadedData->quadNodes[quad], &updateData);
            }
        }
    }

    TESObjectLAND_UpdateCullState(this);

    if (createPhysics) {
        materialProperties->RemoveReference();
    }

    allocScope.Leave();
}
}   // namespace ns_TESObjectLAND_Attach3D

// @f4 0x1403a3ab0
namespace ns_TESObjectLAND_GetMinMaxBlockHeight {
class NiPoint2
{
public:
    NiPoint2() throw() {}
    float x;
    float y;
};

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
    float fOffset;                      // 0x6568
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
                fHeight = pData->fHeights[iblock * 0x121 + i] + pData->fOffset;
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

// @f4 0x1403a3b70
namespace ns_TESObjectLAND_GetMinMaxLandHeight {
struct FloatPair {
    float min;
    float max;
};

struct Bounds {
    uint8_t unk00[0x63b8];
    FloatPair extent;
};

struct Child {
    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* unkc8;
};

struct Object {
    uint8_t unk00[0x28];
    uint8_t flags;
    uint8_t unk29[7];
    Child* child;
    uint8_t unk38[8];
    Bounds* bounds;
};

extern float real_7f7fffff;
extern float real_ff7fffff;
extern float real_c5000000;

void TESObjectLAND_GetMinMaxBlockHeight(Object* obj, FloatPair* out, int index);
float TESWorldSpace_GetDefaultLandHeight(void* arg);

FloatPair* TESObjectLAND_GetMinMaxLandHeight(Object* obj, FloatPair* out)
{
    if (!obj->bounds)
    {
        out->min = 3.4028234663852886e38f;
        out->max = -3.4028234663852886e38f;
        return out;
    }
    if (real_7f7fffff == obj->bounds->extent.min || real_ff7fffff == obj->bounds->extent.max)
    {
        if (obj->flags & 1)
        {
            for (int i = 0; i < 4; ++i)
            {
                FloatPair local;
                TESObjectLAND_GetMinMaxBlockHeight(obj, &local, i);
                if (local.min < obj->bounds->extent.min)
                    obj->bounds->extent.min = local.min;
                if (local.max > obj->bounds->extent.max)
                    obj->bounds->extent.max = local.max;
            }
        }
        else
        {
            float first = real_c5000000;
            Child* firstChild = obj->child;
            if (firstChild && !(firstChild->flags & 1) && firstChild->unkc8)
                first = TESWorldSpace_GetDefaultLandHeight(firstChild->unkc8);
            float second = real_c5000000;
            Child* secondChild = obj->child;
            if (secondChild && !(secondChild->flags & 1) && secondChild->unkc8)
                second = TESWorldSpace_GetDefaultLandHeight(secondChild->unkc8);
            FloatPair local;
            local.max = first;
            local.min = second;
            obj->bounds->extent = local;
        }
    }
    *out = obj->bounds->extent;
    return out;
}
}   // namespace ns_TESObjectLAND_GetMinMaxLandHeight
