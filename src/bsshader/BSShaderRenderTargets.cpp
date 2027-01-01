// Functions of bsshader/BSShaderRenderTargets in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "enums/BSGraphics_RenderTargetManager_TARGET_PERSISTENCY.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

// @f4 0x142896670  bsshader/BSShaderRenderTargets.cpp:767
// mov eax, dword ptr [rip -> BSShaderRenderTargets_saoZMipCount]. // src: reasoned name

extern "C" { extern int BSShaderRenderTargets_saoZMipCount; }

int BSShaderRenderTargets_GetSAOZMipCount(void)
{
    return BSShaderRenderTargets_saoZMipCount;
}

// @f4 0x142896680  bsshader/BSShaderRenderTargets.cpp:219
namespace ns_BSShaderRenderTargets_Create {
// Creates the renderer's colour, depth and cube render targets at start-up.

struct BSGraphics_RenderTargetProperties {
    unsigned uiWidth;
    unsigned uiHeight;
    unsigned eFormat;
    unsigned uiMultiSample;
    unsigned char bCopyable;
    unsigned char bSupportUnorderedAccess;
    unsigned char bAllowMipGeneration;
    unsigned char bForceLinear;
    int iMipLevel;
    unsigned uiTextureTarget;
    bool bEnableFastClear;
    BSGraphics_RenderTargetProperties(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e, int mip, unsigned parent, bool dynamic)
        : uiWidth(w), uiHeight(h), eFormat(fmt), uiMultiSample(0), bCopyable(a), bSupportUnorderedAccess(b), bAllowMipGeneration(c),
          bForceLinear(e), iMipLevel(mip), uiTextureTarget(parent), bEnableFastClear(dynamic) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct BSGraphics_DepthStencilTargetProperties {
    unsigned uiWidth;
    unsigned uiHeight;
    unsigned uiArraySize;
    unsigned uiMultiSample;
    unsigned iAlias;
    unsigned char bSampleable;
    unsigned char bHTILE;
    unsigned char Stencil;
    unsigned char Use16BitsDepth;
    BSGraphics_DepthStencilTargetProperties(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e)
        : uiWidth(w), uiHeight(h), uiArraySize(1), uiMultiSample(fmt), iAlias(0), bSampleable(a), bHTILE(b), Stencil(c),
          Use16BitsDepth(e) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct BSGraphics_CubeMapRenderTargetProperties {
    unsigned uiWidth;
    unsigned uiHeight;
    unsigned eFormat;
    unsigned uiMultiSample;
    bool bSampleable;
    int iAlias;
    int i360Alias;
    int i360Group;
    unsigned i360TileHeight;
    BSGraphics_CubeMapRenderTargetProperties(unsigned w, unsigned h, unsigned fmt)
        : uiWidth(w), uiHeight(h), eFormat(fmt), uiMultiSample(0), bSampleable(false), iAlias(-1), i360Alias(-1), i360Group(-1),
          i360TileHeight(0) {}
};

struct TargetManager;
struct RenderSettings;
extern RenderSettings ImageSpaceEffectHDR_spAdaptedLight;
extern TargetManager BSGraphics_gRenderTargetManager;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, BSShaderRenderTargets_saoZMipCount;
extern unsigned SAVEGAME_SCREENSHOT_DIMS, SAVEGAME_SCREENSHOT_DIMS_y, SAVEGAME_SCREENSHOT_DIMS_WS, SAVEGAME_SCREENSHOT_DIMS_WS_y;
extern unsigned MAX_LENSFLARE_LIGHTS, uPipboyTargetWidth_uValue_str, uPipboyTargetHeight_uValue_str, iShadowMapResolution_uValue_str, BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;
extern bool BSShaderManager_St_bDeferredRGBEmit, BSShaderManager_St_bDeferredRGBSpec, bComputeShaderDeferredTiledLighting_uValue_str, bNVGodraysEnable_uValue_str;
void ImageSpaceTexture_ClearTexture(RenderSettings*);
void BSGraphics_RenderTargetManager_CreateRenderTarget(TargetManager*, unsigned, const BSGraphics_RenderTargetProperties*, unsigned char);
void BSGraphics_RenderTargetManager_CreateDepthStencilTarget(TargetManager*, unsigned, const BSGraphics_DepthStencilTargetProperties*, unsigned char);
void BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget(TargetManager*, unsigned, const BSGraphics_CubeMapRenderTargetProperties*, unsigned char);
void NVGodrays_GetBufferProperties(unsigned*, unsigned*);
inline void BSGraphics_RenderTargetProperties::Create(unsigned slot, unsigned char mode) { BSGraphics_RenderTargetManager_CreateRenderTarget(&BSGraphics_gRenderTargetManager, slot, this, mode); }
inline void BSGraphics_DepthStencilTargetProperties::Create(unsigned slot, unsigned char mode) { BSGraphics_RenderTargetManager_CreateDepthStencilTarget(&BSGraphics_gRenderTargetManager, slot, this, mode); }

void BSShaderRenderTargets_Create() {
    ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    unsigned width = BSGraphics_gState_uiBackBufferWidth;
    unsigned height = BSGraphics_gState_uiBackBufferHeight;
    {
        BSGraphics_RenderTargetProperties t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(14);
        t.Create(13, 0);
        t.bSupportUnorderedAccess = 1;
        t.Create(2);
        t.bCopyable = 0;
        t.Create(1);
        t.bEnableFastClear = false;
        BSGraphics_DepthStencilTargetProperties dsprop(width, height, 0, 1, 0, 1, 0);
        dsprop.Create(4, 0);
        dsprop.bHTILE = 1;
        dsprop.Create(1);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 10, 0, 0, 0, 0, -1, 0, false);
        t.Create(84);
        t.Create(85);
    }
    {
        BSGraphics_RenderTargetProperties t(width >> 1ull, height >> 1ull, 29, 0, 0, 0, 0, -1, 0, false);
        BSGraphics_RenderTargetProperties prop3(width >> 1ull, height >> 1ull, 34, 0, 0, 0, 0, -1, 0, false);
        BSGraphics_RenderTargetProperties prop4(width >> 1ull, height >> 1ull, 41, 0, 0, 0, 0, -1, 0, false);
        BSGraphics_DepthStencilTargetProperties dsprop(width >> 1ull, height >> 1ull, 0, 1, 0, 1, 0);
        t.Create(5);
        t.Create(6, 0);
        t.Create(7);
        prop3.Create(4);
        dsprop.Create(2, 0);
        prop4.Create(8);
    }
    {
        bool bwideScreen = !((float)height / (float)width >= 0.75f);
        BSGraphics_RenderTargetProperties t(bwideScreen ? SAVEGAME_SCREENSHOT_DIMS_WS : SAVEGAME_SCREENSHOT_DIMS, bwideScreen ? SAVEGAME_SCREENSHOT_DIMS_WS_y : SAVEGAME_SCREENSHOT_DIMS_y, 28, 0, 0, 0, 1, -1,
                      0, false);
        t.Create(3);
    }
    {
        BSGraphics_RenderTargetProperties t(128, 102, 87, 0, 0, 0, 1, -1, 0, false);
        t.Create(99, 2);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 4, height / 4, 26, 0, 1, 0, 0, -1, 0, false);
        t.Create(68);
        t.Create(69);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(15);
        t.Create(62);
        t.Create(63);
    }
    {
        BSGraphics_RenderTargetProperties t(1024, 1024, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(64);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(27);
        t.Create(28, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(26);
        if (BSShaderManager_St_bDeferredRGBEmit)
            t.Create(31);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(30);
        t.bEnableFastClear = false;
        t.bSupportUnorderedAccess = 1;
        t.Create(37);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(58);
        t.Create(59);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(39);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 34, 0, 0, 0, 0, -1, 0, true);
        t.Create(32);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(19);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 61, 0, 0, 0, 1, -1, 0, true);
        t.Create(20);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(21, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(22, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(23, 0);
    }
    {
        BSGraphics_DepthStencilTargetProperties dsprop(width / 2, height / 2, 0, 1, 0, 1, 0);
        dsprop.Create(11, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(512, 512, 61, 0, 0, 0, 0, -1, 0, true);
        t.Create(86, 0);
    }
    {
        BSGraphics_DepthStencilTargetProperties dsprop(512, 512, 0, 1, 0, 0, 1);
        dsprop.Create(8);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 4, height / 4, 24, 0, 1, 0, 0, -1, 0, false);
        t.Create(24);
        t.Create(25);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(38, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 41, 0, 1, 1, 0, -1, 0, false);
        t.Create(40);
    }
    {
        unsigned minDim = BSGraphics_gState_uiBackBufferWidth <= BSGraphics_gState_uiBackBufferHeight ? BSGraphics_gState_uiBackBufferWidth : BSGraphics_gState_uiBackBufferHeight;
        unsigned k = 0;
        while (minDim >= (1u << k))
            ++k;
        BSShaderRenderTargets_saoZMipCount = k > 5 ? 5 : k;
        for (unsigned i = 0; i < BSShaderRenderTargets_saoZMipCount; ++i) {
            unsigned currHeight = height >> i;
            unsigned currWidth = width >> i;
            if (!currHeight || !currWidth) {
                BSShaderRenderTargets_saoZMipCount = i;
                break;
            }
            BSGraphics_RenderTargetProperties t(currWidth, currHeight, 41, 0, 1, 0, 0, -1, 0, false);
            t.iMipLevel = (int)i;
            t.uiTextureTarget = 40;
            t.Create(41 + i);
        }
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(52);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(53);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(54);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(55);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(56);
    }
    {
        BSGraphics_RenderTargetProperties t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(57, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(MAX_LENSFLARE_LIGHTS, 1, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(65, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(uPipboyTargetWidth_uValue_str, uPipboyTargetHeight_uValue_str, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(60);
        t.Create(61);
    }
    {
        BSGraphics_DepthStencilTargetProperties dsprop(uPipboyTargetWidth_uValue_str, uPipboyTargetHeight_uValue_str, 0, 1, 0, 1, 1);
        dsprop.Create(3, 0);
    }
    {
        BSGraphics_RenderTargetProperties t(1024, 1024, 28, 0, 0, 1, 0, -1, 0, true);
        t.Create(16, 2);
        t.Create(17, 2);
        t.Create(18, 2);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(29);
    }
    {
        BSGraphics_RenderTargetProperties t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(33);
        if (BSShaderManager_St_bDeferredRGBSpec)
            t.Create(34);
        if (bComputeShaderDeferredTiledLighting_uValue_str) {
            t.bSupportUnorderedAccess = 1;
            t.bEnableFastClear = false;
            t.Create(35);
            if (BSShaderManager_St_bDeferredRGBSpec)
                t.Create(36);
        }
    }
    {
        BSGraphics_DepthStencilTargetProperties dsprop(iShadowMapResolution_uValue_str, iShadowMapResolution_uValue_str, 0, 1, 1, 0, 1);
        dsprop.Create(5);
        dsprop.uiArraySize = BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;
        dsprop.Create(6);
    }
    {
        BSGraphics_RenderTargetProperties t(512, 512, 10, 0, 0, 0, 0, -1, 0, true);
        t.Create(10);
        t.Create(11);
    }
    {
        BSGraphics_CubeMapRenderTargetProperties c(512, 512, 26);
        BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget(&BSGraphics_gRenderTargetManager, 0, &c, BSGraphics::RenderTargetManager_TARGET_PERSISTENCY::TARGET_PERSISTENCY_ALWAYS);
    }
    {
        BSGraphics_DepthStencilTargetProperties dsprop(512, 512, 0, 1, 0, 1, 0);
        dsprop.Create(7, 0);
    }
    for (int itarget = 70; width > 1 || height > 1; ++itarget) {
        if (width % 4 == 0)
            width = width / 4;
        else
            width = width / 4 + 1;
        if (width < 1)
            width = 1;
        if (height % 4 == 0)
            height = height / 4;
        else
            height = height / 4 + 1;
        if (height < 1)
            height = 1;
        BSGraphics_RenderTargetProperties t(width, height, 26, 0, 1, 0, 0, -1, 0, false);
        if (itarget == 70 || (height == 1 && width == 1)) {
            t.Create(itarget);
            if (height == 1 && width == 1)
                t.Create(++itarget);
        } else {
            t.Create(itarget, 0);
            if (height == 1 && width == 1)
                t.Create(++itarget);
        }
    }
    if (bNVGodraysEnable_uValue_str) {
        unsigned godrays_downsample_steps;
        unsigned godrays_msaa_samples;
        NVGodrays_GetBufferProperties(&godrays_downsample_steps, &godrays_msaa_samples);
        BSGraphics_DepthStencilTargetProperties dsprop(1, 1, godrays_msaa_samples, 1, 0, 1, 0);
        dsprop.Create(10);
    }
}
}   // namespace ns_BSShaderRenderTargets_Create

// @f4 0x1428975c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderRenderTargets_lambda_c92cf1b4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderRenderTargets_lambda_c92cf1b4_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BSShaderRenderTargets_lambda_c92cf1b4_operator_call

// @f4 0x142897650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderRenderTargets_lambda_d5f144a1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderRenderTargets_lambda_d5f144a1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderRenderTargets_lambda_d5f144a1_operator_call

// @f4 0x142897670  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderRenderTargets_lambda_d5f144a1_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x142b4ee80  bsshader/BSShaderRenderTargets.cpp:28
namespace ns_init_uPipboyTargetWidth {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting uPipboyTargetWidth;   // INIPrefSetting "uPipboyTargetWidth:Display"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_uPipboyTargetWidth();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "uPipboyTargetWidth:Display": registers it with the INIPrefSettingCollection.
// src: STRING "uPipboyTargetWidth:Display" (the key of the setting at uPipboyTargetWidth)
void InitINIPrefSetting_uPipboyTargetWidth_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&uPipboyTargetWidth);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uPipboyTargetWidth);
}
}   // namespace ns_init_uPipboyTargetWidth

// @f4 0x142c0b530
namespace ns_atexit_uPipboyTargetWidth {


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* uPipboyTargetWidth;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uPipboyTargetWidth:Display" (the key of the setting at uPipboyTargetWidth)
void DestroyINIPrefSetting_uPipboyTargetWidth_Display()
{
	uPipboyTargetWidth = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&uPipboyTargetWidth));
	Setting_dtor(&uPipboyTargetWidth);
}
}   // namespace ns_atexit_uPipboyTargetWidth
