// Functions of bsshader/BSShadowDirectionalLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1428ca7d0
namespace ns_BSShadowDirectionalLight_AccumulateFromLists {
struct NiCamera;
struct NiPlane_ctor_void_ {
    float normal[3];
    float constant;
    NiPlane_ctor_void_();
};

struct NiFrustumPlanes {
    NiPlane_ctor_void_ planes[6];
    uint32_t activePlanes;
    uint32_t basePlanes;

    NiFrustumPlanes() : activePlanes(0x3f), basePlanes(0x3f) {}
    void Set(const void* frustum, const void* transform);
};

struct GeometryList_BSTObjectArena_dtor_Precipitation {
    void* head;
    void** tail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t count;

    GeometryList_BSTObjectArena_dtor_Precipitation() : head(0), tail(&head), unk10(0), unk18(0), unk20(0), unk28(0), count(0) {}
    ~GeometryList_BSTObjectArena_dtor_Precipitation();
};

struct PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor {
    void* head;
    void** tail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t count;
    void* unk38;

    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor() : head(0), tail(&head), unk10(0), unk18(0), unk20(0), unk28(0), count(0), unk38(0) {}
    ~PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor();
};

struct ShadowSceneState;

struct BSShaderAccumulator {
    uint64_t header[12];
    GeometryList_BSTObjectArena_dtor_Precipitation geometry;
    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor firstPasses;
    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor secondPasses;
    PassList_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor thirdPasses;
    void* unk158;
    NiCamera* camera;
    bool renderingShadows;
    bool unk169;
    bool unk16a;

    BSShaderAccumulator() : unk158(0), camera(0), renderingShadows(false), unk169(false), unk16a(false) {}
    ~BSShaderAccumulator() { BSCullingGroup_Cleanup(true, true); }

    void BSCullingGroup_StartAdding(NiCamera* camera);
    void BSCullingGroup_SetCamera(NiCamera* camera);
    void BSCullingGroup_SetClipPlanes(const void* planes);
    void BSCullingGroup_Process(bool start);
    void BSCullingGroup_AccumulatePasses(ShadowSceneState* state);
    void BSCullingGroup_Cleanup(bool flush, bool sort);
    void CullingJob_AddGroupToBatch(bool first, bool reuse, ShadowSceneState* state, NiCamera* camera, const void* planes);
};

struct ShadowSceneState {
    uint8_t data00[0x10];
    NiCamera* camera;
};

struct ShadowMapData {
    uint8_t data00[0x18];
    NiCamera* camera;
    uint8_t data20[0x8c];
    uint8_t clipPlanes[0x70];
    bool unk11c;
    uint8_t data11d[2];
    bool hasClipPlanes;
    uint8_t data120[0x30];
    void* unk150;
    uint32_t mode;
    uint8_t data15c[0x2c];
    void* unk188;
};

struct ShadowEntry {
    uint8_t data00[0x40];
    NiCamera* camera;
    ShadowSceneState* state;
    uint8_t data50[0x90];
    ShadowMapData* data;
    uint8_t datae8[8];
};

void BSGeometryListCullingProcess_ClearCollectedGeometry(ShadowMapData* renderer);
bool BSPreCulledObjects_QEnabled();
void BSPreCulledObjects_SetTempDisabled(bool begin, bool flag);
void BSPreCulledObjects_AddToShadowCullingGroup(BSShaderAccumulator* accumulator);
void BSCullingGroup_SetCompoundFrustum(BSShaderAccumulator* accumulator, void* value);
void BSShaderAccumulator_ClearDebugStats(ShadowSceneState* state);
bool CullingJob_QBatchEnabled();
void CullingJob_BeginBatch();
void CullingJob_EndBatch();

static inline uint8_t* NiCameraField(NiCamera* camera, size_t offset)
{
    return reinterpret_cast<uint8_t*>(camera) + offset;
}

struct ShadowLightState {
    uint8_t data00[0x173];
    bool unk173;
    uint8_t data174[0x1c];
    uint32_t entryCount;
    ShadowEntry* entries;
    uint8_t data1a0[0x120];
    NiCamera* camera;
    ShadowMapData* renderer;

    void BSShadowDirectionalLight_AccumulateFromLists(BSShaderAccumulator* accumulator);
};

void ShadowLightState::BSShadowDirectionalLight_AccumulateFromLists(BSShaderAccumulator* accumulator)
{
    BSGeometryListCullingProcess_ClearCollectedGeometry(renderer);
    renderer->mode = unk173 ? 4 : 3;
    renderer->unk11c = false;
    renderer->unk150 = entries->data->unk150;
    renderer->unk188 = entries->data->unk188;
    renderer->camera = camera;
    if (BSPreCulledObjects_QEnabled()) {
        BSShaderAccumulator local;
        local.BSCullingGroup_StartAdding(camera);
        BSCullingGroup_SetCompoundFrustum(&local, renderer->unk188);
        ShadowMapData* state = renderer;
        if (state->hasClipPlanes)
            local.BSCullingGroup_SetClipPlanes(state->clipPlanes);
        BSPreCulledObjects_SetTempDisabled(true, false);
        BSPreCulledObjects_AddToShadowCullingGroup(&local);
        for (uint32_t i = 0; i < entryCount; ++i) {
            BSShaderAccumulator_ClearDebugStats(entries[i].state);
            NiCamera* entryCamera = entries[i].camera;
            local.camera = entryCamera;
            NiFrustumPlanes planes;
            planes.Set(NiCameraField(entryCamera, 0x160), NiCameraField(entryCamera, 0x70));
            local.BSCullingGroup_SetClipPlanes(&planes);
            ShadowMapData* data = entries[i].data;
            if (data->hasClipPlanes)
                local.BSCullingGroup_SetClipPlanes(data->clipPlanes);
            local.BSCullingGroup_Process(false);
            local.BSCullingGroup_AccumulatePasses(entries[i].state);
        }
        BSPreCulledObjects_SetTempDisabled(false, false);
    } else {
        accumulator->BSCullingGroup_SetCamera(camera);
        BSCullingGroup_SetCompoundFrustum(accumulator, renderer->unk188);
        ShadowMapData* state = renderer;
        if (state->hasClipPlanes)
            accumulator->BSCullingGroup_SetClipPlanes(state->clipPlanes);
        if (CullingJob_QBatchEnabled()) {
            CullingJob_BeginBatch();
            accumulator->CullingJob_AddGroupToBatch(true, false, 0, 0, 0);
            for (uint32_t i = 0; i < entryCount; ++i) {
                BSShaderAccumulator_ClearDebugStats(entries[i].state);
                ShadowMapData* data = entries[i].data;
                accumulator->CullingJob_AddGroupToBatch(false, true, entries[i].state, entries[i].camera, data->hasClipPlanes ? data->clipPlanes : 0);
            }
            CullingJob_EndBatch();
        } else {
            accumulator->BSCullingGroup_Process(true);
            accumulator->renderingShadows = true;
            for (uint32_t i = 0; i < entryCount; ++i) {
                BSShaderAccumulator_ClearDebugStats(entries[i].state);
                accumulator->BSCullingGroup_SetCamera(entries[i].camera);
                entries[i].state->camera = entries[i].camera;
                ShadowMapData* data = entries[i].data;
                if (data->hasClipPlanes)
                    accumulator->BSCullingGroup_SetClipPlanes(data->clipPlanes);
                accumulator->BSCullingGroup_Process(false);
                accumulator->BSCullingGroup_AccumulatePasses(entries[i].state);
            }
            accumulator->renderingShadows = false;
        }
    }
}
}   // namespace ns_BSShadowDirectionalLight_AccumulateFromLists

// @f4 0x142c0b8b0
namespace ns_atexit_fDirShadowDistance {
// src: PC_PDB_2019 0x142b4fcc0: fDirShadowDistance. One definition, two functions: its dynamic initializer 0x142b4fcc0 and its atexit
// destructor 0x142c0b8b0.
SettingT<INIPrefSettingCollection> fDirShadowDistance("fDirShadowDistance:Display", 3000.0f);
}   // namespace ns_atexit_fDirShadowDistance

// @f4 0x142c0b8f0
namespace ns_atexit_fShadowBiasScale {
// src: PC_PDB_2019 0x142b4fd30: fShadowBiasScale. One definition, two functions: its dynamic initializer 0x142b4fd30 and its atexit
// destructor 0x142c0b8f0.
SettingT<INIPrefSettingCollection> fShadowBiasScale("fShadowBiasScale:Display", 1.0f);
}   // namespace ns_atexit_fShadowBiasScale

// @f4 0x142c0b970
namespace ns_atexit_fSunShadowUpdateTime {
// src: PC_PDB_2019 0x142b4fe10: fSunShadowUpdateTime. One definition, two functions: its dynamic initializer 0x142b4fe10 and its atexit
// destructor 0x142c0b970.
SettingT<INISettingCollection> fSunShadowUpdateTime("fSunShadowUpdateTime:Display", 1.0f);
}   // namespace ns_atexit_fSunShadowUpdateTime
