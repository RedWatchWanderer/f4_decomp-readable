// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>

// @f4 0x14127b640
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PowerArmorGeometry_InitializePAHUDGeom {
// HUDMenu.cpp: setup of the power armor HUD renderer (Interface3D offscreen
// renderer, dash dial attachment, dash lights and HUD marker objects).

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// ---------------------------------------------------------------------------
// Engine types this unit's own headers provide.
// ---------------------------------------------------------------------------

// Interned string handle. The shared header does not declare its members yet.
class BSFixedString
{
public:
    BSFixedString(const char* a_string);
    ~BSFixedString();

    const void* pData;
};

class NiColor
{
public:
    NiColor(float a_red, float a_green, float a_blue)
        : red(a_red), green(a_green), blue(a_blue) {}

    float red;
    float green;
    float blue;
};

class NiCamera;

// Per-frame update request block passed to the 3D processing helper.
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                // 00
    NiCamera* pCamera;          // 08
    uint32_t uiFlags;           // 10
    uint32_t uiRenderObjects;   // 14
    uint32_t uiFadeNodeDepth;   // 18
};

class NiAVObject
{
public:
    // Virtual table slots above the two this code uses.
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160();

    virtual void SetDisable(bool a_disable);                             // 0x168
    virtual NiAVObject* GetObjectByName(const BSFixedString& a_name);    // 0x170

    void* unk08_; void* unk10_; void* unk18_; void* unk20_; void* unk28_;
    void* unk30_; void* unk38_; void* unk40_; void* unk48_; void* unk50_;
    void* unk58_;

    float unk60;
    float unk64;
    float unk68;
};

class NiNode : public NiAVObject {};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class PlayerCharacter
{
public:
    bool IsPipboyLightOn() const;
};

// Depth priority for Interface3D renderers; the value this menu uses is 6
// (enumerator names reasoned from use).
enum UI_DEPTH_PRIORITY
{
    kUIDepthDefault = 0,
    kUIDepthPowerArmorHUD = 6
};

namespace Interface3D
{
    // Screen, post-effect, background and menu-size selections of the renderers.
    enum ScreenMode
    {
        kScreenModeDefault = 0,
        kScreenModePowerArmor = 2
    };
    enum PostEffect
    {
        kPostEffectDefault = 0,
        kPostEffectPowerArmor = 2
    };
    enum BackgroundMode
    {
        kBackgroundModeSolid = 0
    };
    enum OffscreenMenuSize
    {
        kOffscreenMenuSizeDefault = 0,
        kOffscreenMenuSizePowerArmor = 1
    };

    class Renderer
    {
    public:
        static Renderer* GetByName(const BSFixedString& a_name);
        static Renderer* Create(const BSFixedString& a_name, UI_DEPTH_PRIORITY a_priority,
                                float a_depth, bool a_visible);
        void MainScreen_SetBackgroundMode(BackgroundMode a_mode);
        void MainScreen_SetScreenAttached3D(NiAVObject* a_object);
        void MainScreen_EnableScreenAttached3DMasking(const char* a_left, const char* a_right);
        void Offscreen_SetRenderTargetSize(OffscreenMenuSize a_size);
        void Offscreen_SetDisplayMode(ScreenMode a_mode, const char* a_left, const char* a_right);
        void Offscreen_SetPostEffect(PostEffect a_effect);
        void Offscreen_AddLight(NiPoint3 a_position, NiColor a_colorFrom, NiColor a_colorTo,
                                float a_duration);

        void* unk00; void* unk08; void* unk10; void* unk18; void* unk20;
        void* unk28; void* unk30; void* unk38; void* unk40;

        float unk48;
        uint32_t unk4C;
        uint8_t unk50;
        uint8_t unk51;
        uint8_t unk52;
        uint8_t unk53;
    };
}

// ---------------------------------------------------------------------------
// The menu object (layout from the class record; only the dash members are
// touched here).
// ---------------------------------------------------------------------------

class PowerArmorGeometry
{
    void InitializePAHUDGeom();

    // Base objects, value event sinks and pipboy effect pointer.
    void* unk00; void* unk08; void* unk10; void* unk18; void* unk20;
    void* unk28; void* unk30; void* unk38; void* unk40; void* unk48;
    void* unk50; void* unk58; void* unk60; void* unk68; void* unk70;
    void* unk78; void* unk80; void* unk88; void* unk90; void* unk98;
    void* unkA0; void* unkA8; void* unkB0; void* unkB8; void* unkC0;
    void* unkC8; void* unkD0; void* unkD8;

    void* pPAPipboyEffect;             // 0xE0
    NiPointer<NiNode> spPADashDials;   // 0xE8
    void* unkF0;                       // 0xF0 (spPipboyPAGlass)
    NiAVObject* pPADashLightSpot;      // 0xF8
    NiAVObject* pPADashLightScope;     // 0x100
    NiAVObject* pPADashLightAux;       // 0x108

    // Queued 3D queue, HUD mode set, radiation smoother, rain pointers, flags.
    void* unk110; void* unk118; void* unk120; void* unk128; void* unk130;
    void* unk138; void* unk140; void* unk148; void* unk150; void* unk158;
    void* unk160; void* unk168; void* unk170;
};

// ---------------------------------------------------------------------------
// Image state.
// ---------------------------------------------------------------------------

// Function-local static renderer name and its init guard.
extern BSFixedString PowerArmorRendererStr_HUDMenu;    // PowerArmorRendererStr
extern unsigned int S47_HUDMenu;     // $S47 guard
extern unsigned char atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr;    // unnamed static destructor

extern unsigned int BSGraphics_gState_uiBackBufferWidth;     // screen width
extern unsigned int BSGraphics_gState_uiBackBufferHeight;     // screen height
extern float real_3fcccccd;            // reference aspect ratio
extern float real_38d1b717;            // aspect tolerance
extern PlayerCharacter* pPlayer_2; // the player

extern float fUIPowerArmorGeometry_TranslateX_uValue_str;            // wide dash dial offset
extern float fUIPowerArmorGeometry_TranslateY_uValue_str;
extern float fUIPowerArmorGeometry_TranslateZ_uValue_str;
extern float fUIPowerArmorGeometry_TranslateX16x10_uValue_str;            // narrow dash dial offset
extern float fUIPowerArmorGeometry_TranslateY16x10_uValue_str;
extern float fUIPowerArmorGeometry_TranslateZ16x10_uValue_str;

extern float fInventoryLightDiffuseColorR_uValue_str;            // spot light color, duration
extern float fInventoryLightDiffuseColorG_uValue_str;
extern float fInventoryLightDiffuseColorB_uValue_str;
extern float fInventoryLightRadius_uValue_str;
extern float fInventoryLightDimmerValue_uValue_str;
extern float fInventoryLight2DiffuseColorR_uValue_str;            // scope light color, duration
extern float fInventoryLight2DiffuseColorG_uValue_str;
extern float fInventoryLight2DiffuseColorB_uValue_str;
extern float fInventoryLight2Radius_uValue_str;
extern float fInventoryLight2DimmerValue_uValue_str;
extern float fInventoryLight3DiffuseColorR_uValue_str;            // aux light color, duration
extern float fInventoryLight3DiffuseColorG_uValue_str;
extern float fInventoryLight3DiffuseColorB_uValue_str;
extern float fInventoryLight3Radius_uValue_str;
extern float fInventoryLight3DimmerValue_uValue_str;
extern float real_43960000;            // aux light height
extern float fHUDOpacity_uValue_str;            // offscreen render size factor

extern const char* sFlatModelMaterial_uValue_str;      // offscreen display mode string
extern const char* sFlatModelMesh_Shadow_uValue_str;      // screen attached 3D masking strings
extern const char* sFlatModelMaterial_Shadow_uValue_str;

extern "C" int atexit(void (*a_func)(void));
void ProcessForwardableRequest(void* a_object, void* a_update);

// ---------------------------------------------------------------------------
// PowerArmorGeometry::InitializePAHUDGeom
// ---------------------------------------------------------------------------

// src: PC_PDB_2019 0x14127b640
void PowerArmorGeometry::InitializePAHUDGeom()
{
    // Q14: guard, construction and destructor registration of the function-local
    // static PowerArmorRendererStr, written at its addresses.
    unsigned int initFlags = S47_HUDMenu;
    if ((initFlags & 1) == 0) {
        initFlags |= 1;
        S47_HUDMenu = initFlags;
        ::new (&PowerArmorRendererStr_HUDMenu) BSFixedString("PowerArmorRenderer");
        atexit(reinterpret_cast<void (*)(void)>(&atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr));
    }

    Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(PowerArmorRendererStr_HUDMenu);
    if (!renderer)
        renderer = Interface3D::Renderer::Create(PowerArmorRendererStr_HUDMenu, kUIDepthPowerArmorHUD, 0.0f, false);

    renderer->MainScreen_SetScreenAttached3D(spPADashDials);

    float aspectDiff = fabsf(real_3fcccccd - static_cast<float>(BSGraphics_gState_uiBackBufferWidth) / static_cast<float>(BSGraphics_gState_uiBackBufferHeight));
    float translateX;
    float translateY;
    float translateZ;
    if (aspectDiff <= real_38d1b717) {
        translateX = fUIPowerArmorGeometry_TranslateX16x10_uValue_str;
        translateY = fUIPowerArmorGeometry_TranslateY16x10_uValue_str;
        translateZ = fUIPowerArmorGeometry_TranslateZ16x10_uValue_str;
    } else {
        translateX = fUIPowerArmorGeometry_TranslateX_uValue_str;
        translateY = fUIPowerArmorGeometry_TranslateY_uValue_str;
        translateZ = fUIPowerArmorGeometry_TranslateZ_uValue_str;
    }
    NiAVObject* pDashDials = spPADashDials;
    pDashDials->unk60 = translateX;
    pDashDials->unk64 = translateY;
    pDashDials->unk68 = translateZ;

    NiUpdateData data;
    ProcessForwardableRequest(pDashDials, &data);

    pPADashLightSpot->SetDisable(pPlayer_2->IsPipboyLightOn());
    pPADashLightScope->SetDisable(true);
    pPADashLightAux->SetDisable(true);

    renderer->Offscreen_AddLight(NiPoint3(0, 0, 0),
                                 NiColor(fInventoryLightDiffuseColorR_uValue_str, fInventoryLightDiffuseColorG_uValue_str, fInventoryLightDiffuseColorB_uValue_str),
                                 NiColor(fInventoryLightRadius_uValue_str, 0.0f, 0.0f),
                                 fInventoryLightDimmerValue_uValue_str);
    renderer->Offscreen_AddLight(NiPoint3(0, 0, 0),
                                 NiColor(fInventoryLight2DiffuseColorR_uValue_str, fInventoryLight2DiffuseColorG_uValue_str, fInventoryLight2DiffuseColorB_uValue_str),
                                 NiColor(fInventoryLight2Radius_uValue_str, 0.0f, 0.0f),
                                 fInventoryLight2DimmerValue_uValue_str);
    renderer->Offscreen_AddLight(NiPoint3(0, real_43960000, 0),
                                 NiColor(fInventoryLight3DiffuseColorR_uValue_str, fInventoryLight3DiffuseColorG_uValue_str, fInventoryLight3DiffuseColorB_uValue_str),
                                 NiColor(fInventoryLight3Radius_uValue_str, 0.0f, 0.0f),
                                 fInventoryLight3DimmerValue_uValue_str);

    renderer->Offscreen_SetDisplayMode(Interface3D::kScreenModePowerArmor, nullptr, sFlatModelMaterial_uValue_str);
    renderer->MainScreen_EnableScreenAttached3DMasking(sFlatModelMesh_Shadow_uValue_str, sFlatModelMaterial_Shadow_uValue_str);
    renderer->Offscreen_SetPostEffect(Interface3D::kPostEffectPowerArmor);
    renderer->unk53 = true;
    renderer->MainScreen_SetBackgroundMode(Interface3D::kBackgroundModeSolid);
    renderer->unk48 = fHUDOpacity_uValue_str;
    renderer->Offscreen_SetRenderTargetSize(Interface3D::kOffscreenMenuSizePowerArmor);

    NiAVObject* marker = spPADashDials->GetObjectByName(BSFixedString("LocMarker"));
    if (marker)
        marker->SetDisable(true);
    marker = spPADashDials->GetObjectByName(BSFixedString("LocMarkerDiscovered"));
    if (marker)
        marker->SetDisable(true);
    marker = spPADashDials->GetObjectByName(BSFixedString("QuestMarker"));
    if (marker)
        marker->SetDisable(true);
    marker = spPADashDials->GetObjectByName(BSFixedString("EnemyMarker"));
    if (marker)
        marker->SetDisable(true);
}
}   // namespace ns_PowerArmorGeometry_InitializePAHUDGeom
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
