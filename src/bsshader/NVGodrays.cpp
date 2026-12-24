// Functions of bsshader/NVGodrays in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x142878490
namespace ns_NVGodrays_Initialize {
// NVIDIA GameWorks god rays library (import names from the executable).
struct ID3D11Device;
struct GFSDK_GodraysLib_Ctx;
struct gfsdk_new_delete_t;
enum GFSDK_GodraysLib_Status
{
    GFSDK_GodraysLib_Status_Ok = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_OpenDX(unsigned int version, GFSDK_GodraysLib_Ctx** ctx,
                                                                      ID3D11Device* const device, unsigned int flags,
                                                                      gfsdk_new_delete_t* allocator);

// One quality preset, 16 bytes.
struct GodraysQualityPreset
{
    uint32_t values[4];
};

extern bool bNVGodraysEnable_uValue_str;                     // god rays enabled
extern int iNVGodraysQuality_uValue_str;                      // god rays quality
extern ID3D11Device* BSGraphics_gRenderer_Data_pDevice;            // renderer device
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;    // library context
extern GodraysQualityPreset QUALITY_SETTINGS[4];  // presets by quality
extern GodraysQualityPreset* NVGodrays_quality_settings;    // current preset
extern bool NVGodrays_override_disable;
extern bool NVGodrays_use_manual_settings;
extern bool NVGodrays_fog_enabled;
extern uint32_t NVGodrays_debug_mode;
extern float NVGodrays_distance_scale;
extern float NVGodrays_override_near_distance;
extern uint32_t NVGodrays_override_grid_resolution;
extern float NVGodrays_fog_multiscatter;
extern void* NVGodrays_absorption_color;
extern uint32_t NVGodrays_absorption_color_z;
extern const float real_3f800000;
extern const float real_bf800000;
extern const float real_3c23d70a;

// src: reasoned name (opens the NVIDIA god rays library and resets its settings).
void InitGodrays()
{
    if (bNVGodraysEnable_uValue_str) {
        GFSDK_GodraysLib_OpenDX(0x10002, &NVGodrays_godrays_ctx, BSGraphics_gRenderer_Data_pDevice, 0, 0);
        NVGodrays_override_disable = false;
        NVGodrays_use_manual_settings = false;
        NVGodrays_debug_mode = 0;
        NVGodrays_distance_scale = real_3f800000;
        NVGodrays_override_near_distance = real_bf800000;
        NVGodrays_fog_multiscatter = real_3c23d70a;
        NVGodrays_fog_enabled = false;
        NVGodrays_absorption_color = 0;
        NVGodrays_absorption_color_z = 0;
        NVGodrays_override_grid_resolution = 0;
        int quality = iNVGodraysQuality_uValue_str;
        if (quality > 3) {
            quality = 3;
        } else if (quality < 0) {
            quality = 0;
        }
        NVGodrays_quality_settings = &QUALITY_SETTINGS[quality];
    }
}
}   // namespace ns_NVGodrays_Initialize

// @f4 0x142878560
namespace ns_NVGodrays_Shutdown {
extern unsigned char bNVGodraysEnable_uValue_str;
extern unsigned __int64 NVGodrays_godrays_ctx;

struct GFSDK_GodraysLib_Ctx;                 // src: PDB 1.10.155
enum GFSDK_GodraysLib_Status { GFSDK_GodraysLib_OK = 0 }; // src: PDB 1.10.155

__declspec(dllimport) GFSDK_GodraysLib_Status __cdecl GFSDK_GodraysLib_Close(GFSDK_GodraysLib_Ctx* ctx); // src: PDB 1.10.155

// NVGodrays::Shutdown  // src: PDB 1.10.155
void NVGodrays_Shutdown()
{
    if (bNVGodraysEnable_uValue_str == 1)
        GFSDK_GodraysLib_Close((GFSDK_GodraysLib_Ctx*)NVGodrays_godrays_ctx);
}
}   // namespace ns_NVGodrays_Shutdown

// @f4 0x142878580
namespace ns_NVGodrays_IsEnabled {
extern uint8_t bNVGodraysEnable_uValue_str;
extern uint8_t NVGodrays_override_disable;

bool NVGodrays_IsEnabled()
{
    if (bNVGodraysEnable_uValue_str != 0) {
        if (NVGodrays_override_disable == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_NVGodrays_IsEnabled

// @f4 0x1428785a0
namespace ns_NVGodrays_GetBufferProperties {
extern uint64_t NVGodrays_quality_settings;

void NVGodrays_GetBufferProperties(uint64_t arg1, uint64_t arg2)
{
    if (!(arg1 == 0)) {
        const uint64_t value1 = NVGodrays_quality_settings;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1);
        *reinterpret_cast<uint32_t*>(arg1) = value2;
        if (!(arg2 == 0)) {
            const uint64_t value4 = NVGodrays_quality_settings;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + 0x4);
            *reinterpret_cast<uint32_t*>(arg2) = value5;
            return;
        }
        return;
    }
    if (!(arg2 == 0)) {
        const uint64_t value1 = NVGodrays_quality_settings;
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x4);
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        return;
    }
    return;
}
}   // namespace ns_NVGodrays_GetBufferProperties

// @f4 0x142878dc0
namespace ns_NVGodrays_SetupDepthPass {
struct IUnk {
    virtual long QueryInterface(void *, void **);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct ID3D11DepthStencilView : IUnk {};
struct GFSDK_GodraysLib_Ctx;
enum GFSDK_GodraysLib_Status { GFSDK_GODRAYS_STATUS_OK = 0 };
__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_GetInternalDepth(
    GFSDK_GodraysLib_Ctx *, ID3D11DepthStencilView **);

struct RenderPassState {
    unsigned int dirty;
    unsigned flags[4];
    unsigned vertexViewsDirty;
    unsigned samplerDirty;
    unsigned char shaderBindings[0xc];
    bool useTexture;
    unsigned char renderBindings[0xa8 - 0x29];
    unsigned int depthMode;
};
struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};
extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
inline RenderPassState &CurrentPassState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct RenderTargetManager {
    unsigned char managerData[0xc80];
};
struct DepthEntry {
    IUnk *res;
    IUnk *views[4][4];
    IUnk *a, *b;
};
struct Quality {
    unsigned bufferSize;
};
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern DepthEntry BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture[];
extern unsigned char BSGraphics_gRenderer;
extern GFSDK_GodraysLib_Ctx *NVGodrays_godrays_ctx;
extern const Quality *NVGodrays_quality_settings;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;

extern unsigned int BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(void *self, int aTarget);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_Renderer_UpdateViewPort(void *self, void *arShadowState, unsigned int aiWidth, unsigned int aiHeight, bool abForceMatchRenderTarget);

static inline void SafeRelease(IUnk *&p) {
    if (p) {
        p->Release();
        p = 0;
    }
}

// src: PC_PDB_2019 0x142878dc0
namespace NVGodrays {
void SetupDepthPass() {
    ID3D11DepthStencilView *pLibDepthTarget;
    GFSDK_GodraysLib_GetInternalDepth(NVGodrays_godrays_ctx, &pLibDepthTarget);
    DepthEntry &e = BSGraphics_gRenderer_Data_pDepthStencilTargetsA_0_pTexture[BSGraphics_RenderTargetManager_GetPlatformTargetFromDepthStencilTarget(&BSGraphics_gRenderTargetManager, 10)];
    if (e.views[0][0] != pLibDepthTarget) {
        IUnk **p = &e.views[0][0];
        for (int i = 0; i < 4; i++, p++) {
            SafeRelease(p[0]);
            SafeRelease(p[4]);
            SafeRelease(p[8]);
            SafeRelease(p[12]);
        }
        SafeRelease(e.res);
        SafeRelease(e.a);
        SafeRelease(e.b);
        e.views[0][0] = pLibDepthTarget;
        pLibDepthTarget->AddRef();
    }
    {
        RenderPassState &state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 10, 3, 0, false);
    {
        RenderPassState &state = CurrentPassState();
        state.dirty |= 1;
        state.useTexture = false;
    }
    for (unsigned i = 0; i < 8; i++)
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, i, -1, 3);
    unsigned shift = NVGodrays_quality_settings->bufferSize;
    unsigned w = BSGraphics_gState_uiBackBufferWidth >> shift;
    unsigned h = BSGraphics_gState_uiBackBufferHeight >> shift;
    BSGraphics_Renderer_UpdateViewPort(&BSGraphics_gRenderer, &CurrentPassState(), w, h, false);
}
}
}   // namespace ns_NVGodrays_SetupDepthPass

// @f4 0x14287a450
namespace ns_NVGodrays_EndAccumulation {
// src: PC_PDB_2019 0x14287a450
// NVGodrays::EndAccumulation
// Original source file: BSShader/NVGodrays.cpp
//
// Hands the frame accumulated on this thread to the Godrays library: the library context the shader
// system created at startup, and the D3D11 device context the thread submits with. Submitting is the
// last thing the function does, so it is reached as a tail call.

struct GFSDK_GodraysLib_Ctx;
struct ID3D11DeviceContext;

enum GFSDK_GodraysLib_Status
{
	GFSDK_GodraysLib_Status_OK = 0
};

__declspec(dllimport) GFSDK_GodraysLib_Status GFSDK_GodraysLib_EndAccumulation(
	GFSDK_GodraysLib_Ctx* ctx, ID3D11DeviceContext* pDeviceContext);

// The godrays library context, created once at startup.
extern GFSDK_GodraysLib_Ctx* NVGodrays_godrays_ctx;

// The per-thread godrays state: the accumulation working area, and the device context this thread
// renders with.
extern __declspec(thread) char tls_start[0xb18];
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

class NVGodrays
{
public:
	static void EndAccumulation();
};

void NVGodrays::EndAccumulation()
{
	GFSDK_GodraysLib_EndAccumulation(NVGodrays_godrays_ctx, BSGraphics_pContext);
}
}   // namespace ns_NVGodrays_EndAccumulation

// @f4 0x14287a9e0
namespace ns_lambda_5b7e26c9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5b7e26c9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5b7e26c9_operator_call

// @f4 0x14287aa70
namespace ns_lambda_5e0ff5a4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_5e0ff5a4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_5e0ff5a4_operator_call

// @f4 0x14287aa90
namespace ns_lambda_5e0ff5a4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_5e0ff5a4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_5e0ff5a4_helper_func_cdecl

// @f4 0x142b4ddd0
namespace ns_init_NVGodrays_absorption_color {
extern unsigned char NVGodrays_absorption_color[];
void BSTPoint3_float_BSTPointDefaultOps_float_ctor(void*);

void init_NVGodrays_absorption_color()
{
    BSTPoint3_float_BSTPointDefaultOps_float_ctor(NVGodrays_absorption_color);
}
}   // namespace ns_init_NVGodrays_absorption_color
