// Functions of bsshader/BSShaderRenderTargets in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142896670
namespace ns_BSShaderRenderTargets_GetSAOZMipCount {
// mov eax, dword ptr [rip -> BSShaderRenderTargets_saoZMipCount]. // src: reasoned name

extern "C" { extern int BSShaderRenderTargets_saoZMipCount; }

int BSShaderRenderTargets_GetSAOZMipCount(void)
{
    return BSShaderRenderTargets_saoZMipCount;
}
}   // namespace ns_BSShaderRenderTargets_GetSAOZMipCount

// @f4 0x142896680
namespace ns_BSShaderRenderTargets_Create {
// Creates the renderer's colour, depth and cube render targets at start-up.

struct ColorTarget {
    unsigned width;
    unsigned height;
    unsigned format;
    unsigned multiSample;
    unsigned char copyable;
    unsigned char unorderedAccess;
    unsigned char mipGeneration;
    unsigned char unk13;
    int mipLevel;
    unsigned parentTarget;
    bool dynamicResolution;
    ColorTarget(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e, int mip, unsigned parent, bool dynamic)
        : width(w), height(h), format(fmt), multiSample(0), copyable(a), unorderedAccess(b), mipGeneration(c),
          unk13(e), mipLevel(mip), parentTarget(parent), dynamicResolution(dynamic) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct DepthTarget {
    unsigned width;
    unsigned height;
    unsigned arraySize;
    unsigned format;
    unsigned multiSample;
    unsigned char stencil;
    unsigned char unk15;
    unsigned char use16bit;
    unsigned char unk17;
    DepthTarget(unsigned w, unsigned h, unsigned fmt, unsigned char a, unsigned char b, unsigned char c,
                unsigned char e)
        : width(w), height(h), arraySize(1), format(fmt), multiSample(0), stencil(a), unk15(b), use16bit(c),
          unk17(e) {}
    void Create(unsigned slot, unsigned char mode = 1);
};

struct CubeTarget {
    unsigned width;
    unsigned height;
    unsigned format;
    unsigned multiSample;
    bool mipGeneration;
    int unk14;
    int unk18;
    int unk1C;
    unsigned unk20;
    CubeTarget(unsigned w, unsigned h, unsigned fmt)
        : width(w), height(h), format(fmt), multiSample(0), mipGeneration(false), unk14(-1), unk18(-1), unk1C(-1),
          unk20(0) {}
};

struct TargetManager;
struct RenderSettings;
extern RenderSettings ImageSpaceEffectHDR_spAdaptedLight;
extern TargetManager BSGraphics_gRenderTargetManager;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight, BSShaderRenderTargets_saoZMipCount;
extern unsigned SAVEGAME_SCREENSHOT_DIMS, SAVEGAME_SCREENSHOT_DIMS_y, SAVEGAME_SCREENSHOT_DIMS_WS, SAVEGAME_SCREENSHOT_DIMS_WS_y;
extern unsigned MAX_LENSFLARE_LIGHTS, uPipboyTargetWidth_uValue_str, uPipboyTargetHeight_uValue_str, iShadowMapResolution_uValue_str, BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;
extern bool BSShaderManager_St_bDeferredRGBEmit, BSShaderManager_St_bDeferredRGBSpec, bComputeShaderDeferredTiledLighting_uValue_str, bNVGodraysEnable_uValue_str;
extern const float real_3f400000;
void ImageSpaceTexture_ClearTexture(RenderSettings*);
void BSGraphics_RenderTargetManager_CreateRenderTarget(TargetManager*, unsigned, const ColorTarget*, unsigned char);
void BSGraphics_RenderTargetManager_CreateDepthStencilTarget(TargetManager*, unsigned, const DepthTarget*, unsigned char);
void BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget(TargetManager*, unsigned, const CubeTarget*, unsigned char);
void NVGodrays_GetBufferProperties(unsigned*, unsigned*);
inline void ColorTarget::Create(unsigned slot, unsigned char mode) { BSGraphics_RenderTargetManager_CreateRenderTarget(&BSGraphics_gRenderTargetManager, slot, this, mode); }
inline void DepthTarget::Create(unsigned slot, unsigned char mode) { BSGraphics_RenderTargetManager_CreateDepthStencilTarget(&BSGraphics_gRenderTargetManager, slot, this, mode); }

void BSShaderRenderTargets_Create() {
    ImageSpaceTexture_ClearTexture(&ImageSpaceEffectHDR_spAdaptedLight);
    unsigned width = BSGraphics_gState_uiBackBufferWidth;
    unsigned height = BSGraphics_gState_uiBackBufferHeight;
    {
        ColorTarget t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(14);
        t.Create(13, 0);
        t.unorderedAccess = 1;
        t.Create(2);
        t.copyable = 0;
        t.Create(1);
        t.dynamicResolution = false;
        DepthTarget d(width, height, 0, 1, 0, 1, 0);
        d.Create(4, 0);
        d.unk15 = 1;
        d.Create(1);
    }
    {
        ColorTarget t(width, height, 10, 0, 0, 0, 0, -1, 0, false);
        t.Create(84);
        t.Create(85);
    }
    {
        ColorTarget t(width >> 1ull, height >> 1ull, 29, 0, 0, 0, 0, -1, 0, false);
        ColorTarget n(width >> 1ull, height >> 1ull, 34, 0, 0, 0, 0, -1, 0, false);
        ColorTarget s(width >> 1ull, height >> 1ull, 41, 0, 0, 0, 0, -1, 0, false);
        DepthTarget d(width >> 1ull, height >> 1ull, 0, 1, 0, 1, 0);
        t.Create(5);
        t.Create(6, 0);
        t.Create(7);
        n.Create(4);
        d.Create(2, 0);
        s.Create(8);
    }
    {
        bool wide = !((float)height / (float)width >= real_3f400000);
        ColorTarget t(wide ? SAVEGAME_SCREENSHOT_DIMS_WS : SAVEGAME_SCREENSHOT_DIMS, wide ? SAVEGAME_SCREENSHOT_DIMS_WS_y : SAVEGAME_SCREENSHOT_DIMS_y, 28, 0, 0, 0, 1, -1,
                      0, false);
        t.Create(3);
    }
    {
        ColorTarget t(128, 102, 87, 0, 0, 0, 1, -1, 0, false);
        t.Create(99, 2);
    }
    {
        ColorTarget t(width / 4, height / 4, 26, 0, 1, 0, 0, -1, 0, false);
        t.Create(68);
        t.Create(69);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(15);
        t.Create(62);
        t.Create(63);
    }
    {
        ColorTarget t(1024, 1024, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(64);
    }
    {
        ColorTarget t(width, height, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(27);
        t.Create(28, 0);
    }
    {
        ColorTarget t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(26);
        if (BSShaderManager_St_bDeferredRGBEmit)
            t.Create(31);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(30);
        t.dynamicResolution = false;
        t.unorderedAccess = 1;
        t.Create(37);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(58);
        t.Create(59);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(39);
    }
    {
        ColorTarget t(width, height, 34, 0, 0, 0, 0, -1, 0, true);
        t.Create(32);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(19);
    }
    {
        ColorTarget t(width / 2, height / 2, 61, 0, 0, 0, 1, -1, 0, true);
        t.Create(20);
    }
    {
        ColorTarget t(width / 2, height / 2, 35, 0, 0, 0, 0, -1, 0, true);
        t.Create(21, 0);
    }
    {
        ColorTarget t(width, height, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(22, 0);
    }
    {
        ColorTarget t(width / 2, height / 2, 29, 0, 0, 0, 0, -1, 0, true);
        t.Create(23, 0);
    }
    {
        DepthTarget d(width / 2, height / 2, 0, 1, 0, 1, 0);
        d.Create(11, 0);
    }
    {
        ColorTarget t(512, 512, 61, 0, 0, 0, 0, -1, 0, true);
        t.Create(86, 0);
    }
    {
        DepthTarget d(512, 512, 0, 1, 0, 0, 1);
        d.Create(8);
    }
    {
        ColorTarget t(width / 4, height / 4, 24, 0, 1, 0, 0, -1, 0, false);
        t.Create(24);
        t.Create(25);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(38, 0);
    }
    {
        ColorTarget t(width, height, 41, 0, 1, 1, 0, -1, 0, false);
        t.Create(40);
    }
    {
        unsigned smaller = BSGraphics_gState_uiBackBufferWidth <= BSGraphics_gState_uiBackBufferHeight ? BSGraphics_gState_uiBackBufferWidth : BSGraphics_gState_uiBackBufferHeight;
        unsigned levels = 0;
        while (smaller >= (1u << levels))
            ++levels;
        BSShaderRenderTargets_saoZMipCount = levels > 5 ? 5 : levels;
        for (unsigned i = 0; i < BSShaderRenderTargets_saoZMipCount; ++i) {
            unsigned h = height >> i;
            unsigned w = width >> i;
            if (!h || !w) {
                BSShaderRenderTargets_saoZMipCount = i;
                break;
            }
            ColorTarget t(w, h, 41, 0, 1, 0, 0, -1, 0, false);
            t.mipLevel = (int)i;
            t.parentTarget = 40;
            t.Create(41 + i);
        }
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(52);
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(53);
    }
    {
        ColorTarget t(width, height, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(54);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(55);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(56);
    }
    {
        ColorTarget t(width / 2, height / 2, 28, 0, 1, 0, 0, -1, 0, false);
        t.Create(57, 0);
    }
    {
        ColorTarget t(MAX_LENSFLARE_LIGHTS, 1, 28, 0, 0, 0, 0, -1, 0, false);
        t.Create(65, 0);
    }
    {
        ColorTarget t(uPipboyTargetWidth_uValue_str, uPipboyTargetHeight_uValue_str, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(60);
        t.Create(61);
    }
    {
        DepthTarget d(uPipboyTargetWidth_uValue_str, uPipboyTargetHeight_uValue_str, 0, 1, 0, 1, 1);
        d.Create(3, 0);
    }
    {
        ColorTarget t(1024, 1024, 28, 0, 0, 1, 0, -1, 0, true);
        t.Create(16, 2);
        t.Create(17, 2);
        t.Create(18, 2);
    }
    {
        ColorTarget t(width, height, 28, 0, 0, 0, 0, -1, 0, true);
        t.Create(29);
    }
    {
        ColorTarget t(width, height, 26, 0, 0, 0, 0, -1, 0, true);
        t.Create(33);
        if (BSShaderManager_St_bDeferredRGBSpec)
            t.Create(34);
        if (bComputeShaderDeferredTiledLighting_uValue_str) {
            t.unorderedAccess = 1;
            t.dynamicResolution = false;
            t.Create(35);
            if (BSShaderManager_St_bDeferredRGBSpec)
                t.Create(36);
        }
    }
    {
        DepthTarget d(iShadowMapResolution_uValue_str, iShadowMapResolution_uValue_str, 0, 1, 1, 0, 1);
        d.Create(5);
        d.arraySize = BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;
        d.Create(6);
    }
    {
        ColorTarget t(512, 512, 10, 0, 0, 0, 0, -1, 0, true);
        t.Create(10);
        t.Create(11);
    }
    {
        CubeTarget c(512, 512, 26);
        BSGraphics_RenderTargetManager_CreateCubeMapRenderTarget(&BSGraphics_gRenderTargetManager, 0, &c, 1);
    }
    {
        DepthTarget d(512, 512, 0, 1, 0, 1, 0);
        d.Create(7, 0);
    }
    for (unsigned slot = 70; width > 1 || height > 1; ++slot) {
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
        ColorTarget t(width, height, 26, 0, 1, 0, 0, -1, 0, false);
        if (slot == 70 || (height == 1 && width == 1)) {
            t.Create(slot);
            if (height == 1 && width == 1)
                t.Create(++slot);
        } else {
            t.Create(slot, 0);
            if (height == 1 && width == 1)
                t.Create(++slot);
        }
    }
    if (bNVGodraysEnable_uValue_str) {
        unsigned quality;
        unsigned format;
        NVGodrays_GetBufferProperties(&quality, &format);
        DepthTarget d(1, 1, format, 1, 0, 1, 0);
        d.Create(10);
    }
}
}   // namespace ns_BSShaderRenderTargets_Create

// @f4 0x1428975c0
namespace ns_BSShaderRenderTargets_lambda_c92cf1b4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderRenderTargets_lambda_c92cf1b4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSShaderRenderTargets_lambda_c92cf1b4_operator_call

// @f4 0x142897650
namespace ns_BSShaderRenderTargets_lambda_d5f144a1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderRenderTargets_lambda_d5f144a1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSShaderRenderTargets_lambda_d5f144a1_operator_call

// @f4 0x142897670
namespace ns_BSShaderRenderTargets_lambda_d5f144a1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderRenderTargets_lambda_d5f144a1_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSShaderRenderTargets_lambda_d5f144a1_helper_func_cdecl

// @f4 0x142b4ee80
namespace ns_init_uPipboyTargetWidth {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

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
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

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
