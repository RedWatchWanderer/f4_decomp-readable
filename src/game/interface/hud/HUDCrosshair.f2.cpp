// Functions of game/interface/hud/HUDCrosshair in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiPoint2.h"

// @f4 0x140a23a10
namespace ns_HUDCrosshair_ctor {
class GFxValue
{
public:
    void* unk00;
    uint32_t flags;
    uint32_t unk0c;
    void* object;
    uint8_t unk18[0x8];
};

struct BSFixedStringCS
{
    uint64_t unk00;
};

struct FXCrosshairBase
{
    uint8_t unk00[0x4d0];
};

struct CrosshairModeSink
{
    uint8_t unk00[0x20];
};

struct RolloverSink
{
    uint8_t unk00[0x18];
};

struct PointerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct DisplayInfo
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct NiPoint2
{
    float x;
    float y;
};

struct Movie
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void getDisplayInfo(DisplayInfo* info);
};

struct Timer
{
    uint8_t unk00[0x1d0];
};

struct Crosshair
{
    void* unk00;
    GFxValue value;
    uint8_t unk28[0x28];
    void* eventSinkVtable;
    uint8_t unk58[0x38];
    PointerArray pointerArray;
    uint8_t unka8[0x50];
    FXCrosshairBase fxBase;
    CrosshairModeSink crosshairModeSink;
    RolloverSink rolloverSink;
    BSFixedStringCS fixedString;
    uint64_t unk608;
    uint64_t unk610;
    float unk618;
    float unk61c;
    float unk620;
    float unk624;
    float unk628;
    uint8_t unk62c;
};

extern "C" {
    extern void* HUDCrosshair_vftable_BSGFxDisplayObject[];
    extern void* HUDCrosshair_vftable_BSTEventSink[];
    extern char str_CrosshairBase_mc[];
    extern char str_None[];
}
extern uint32_t S21_HUDCrosshair;
extern BSFixedStringCS NoneStr;
extern void atexit_nsFlashCrosshair_QCSNone_NoneStr();
extern uint32_t BSGraphics_gState_uiScreenWidth;
extern float fCrosshairAlphaPercent_uValue_str;
extern float real_42c80000;
extern uint8_t bCrosshairEnabled_uValue_str;

const void* nsHUDModes_QCrosshairModesA(Crosshair* self, const GFxValue& value, const char* name);
void HUDComponentBase_ctor(Crosshair* self, const GFxValue& value, const char* name, const void* params);
GFxValue* GetChildElement(GFxValue* parent, GFxValue& result, const char* name);
void HUDCrosshair_FXCrosshairBase_ctor(FXCrosshairBase* fxBase, GFxValue* value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* iface, GFxValue* value, void* object);
void BSTValueEventSink_PlayerCrosshairModeEvent_ctor(CrosshairModeSink* sink);
void BSTValueEventSink_HUDRolloverIsCrime_ctor(RolloverSink* sink);
void BSFixedStringCS_ctor_char(BSFixedStringCS* string, const char* text);
void atexit_atonexit(void (*fn)());
void BSFixedStringCS_ctor_2(BSFixedStringCS* dest, const BSFixedStringCS* source);
Movie* BSGFxObject_GetParentMovie(GFxValue* value);
void HUDComponentBase_SetWidgetDisplayEnabled(Crosshair* self, uint8_t mode);
void BSGFxDisplayObjectScopedUpdate_ctor(Timer* timer, FXCrosshairBase* fxBase);
void BSGFxDisplayObjectScopedUpdate_SetAlpha(Timer* timer, float scale);
void BSGFxDisplayObjectScopedUpdate_dtor(Timer* timer);

Crosshair* HUDCrosshair_ctor(Crosshair* self, const GFxValue& value, const char* name)
{
    const void* params = nsHUDModes_QCrosshairModesA(self, value, name);
    HUDComponentBase_ctor(self, value, name, params);

    FXCrosshairBase* fxBase = &self->fxBase;
    self->unk00 = HUDCrosshair_vftable_BSGFxDisplayObject;
    self->eventSinkVtable = HUDCrosshair_vftable_BSTEventSink;

    {
        GFxValue child;
        GFxValue* childValue = GetChildElement(&self->value, child, str_CrosshairBase_mc);
        HUDCrosshair_FXCrosshairBase_ctor(fxBase, childValue);
        unsigned int childFlags = child.flags >> 6;
        bool isRef = (childFlags & 1) != 0;
        if (isRef)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(child.unk00, &child, child.object);
    }

    BSTValueEventSink_PlayerCrosshairModeEvent_ctor(&self->crosshairModeSink);
    BSTValueEventSink_HUDRolloverIsCrime_ctor(&self->rolloverSink);

    if ((S21_HUDCrosshair & 1) == 0)
    {
        S21_HUDCrosshair |= 1;
        BSFixedStringCS_ctor_char(&NoneStr, str_None);
        atexit_atonexit(atexit_nsFlashCrosshair_QCSNone_NoneStr);
    }
    BSFixedStringCS_ctor_2(&self->fixedString, &NoneStr);

    uint64_t scaleBase = BSGraphics_gState_uiScreenWidth;
    float scale = static_cast<float>(scaleBase);
    self->unk61c = 10.0f;
    self->unk618 = scale;
    self->unk620 = 100.0f;
    self->unk624 = 10.0f;

    float currentScale = fCrosshairAlphaPercent_uValue_str;
    float maxScale = real_42c80000;
    float resultScale;
    if (currentScale > maxScale)
        resultScale = maxScale;
    else if (currentScale < 0.0f)
        resultScale = 0.0f;
    else
        resultScale = currentScale;
    self->unk628 = resultScale;

    self->unk62c = bCrosshairEnabled_uValue_str;

    Movie* movie = BSGFxObject_GetParentMovie(&self->value);
    DisplayInfo display;
    movie->getDisplayInfo(&display);
    NiPoint2 bottomRight = { display.unk08, display.unk0c };
    NiPoint2 topLeft = { display.unk00, display.unk04 };
    self->unk608 = *reinterpret_cast<uint64_t*>(&topLeft);
    self->unk610 = *reinterpret_cast<uint64_t*>(&bottomRight);

    HUDComponentBase_SetWidgetDisplayEnabled(self, self->unk62c);

    {
        PointerArray* array = &self->pointerArray;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
        if (index != 0xffffffff)
        {
            void** data = static_cast<void**>(array->allocator.data);
            void** slot = &data[index];
            if (slot)
                *slot = fxBase;
        }
    }

    Timer timer;
    BSGFxDisplayObjectScopedUpdate_ctor(&timer, fxBase);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(&timer, self->unk628);
    BSGFxDisplayObjectScopedUpdate_dtor(&timer);

    return self;
}
}   // namespace ns_HUDCrosshair_ctor

// @f4 0x140a23dc0
namespace ns_HUDCrosshair_UpdateCrosshairAlpha {
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* self, void* src);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetAlpha(void* self, float value);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* self);
extern "C" float fCrosshairAlphaPercent_uValue_str;
extern "C" float real_42c80000;

struct Cls {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0x530];
    float unk628;
};

extern "C" void HUDCrosshair_UpdateCrosshairAlpha(Cls* self)
{
    float xmm1 = fCrosshairAlphaPercent_uValue_str;
    if (xmm1 == self->unk628) {
        return;
    }
    float xmm0 = real_42c80000;
    if (!(xmm1 > xmm0)) {
        xmm0 = 0.0f;
        if (!(xmm1 < xmm0)) {
            xmm0 = xmm1;
        }
    }
    self->unk628 = xmm0;
    uint8_t local[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(local, &self->unk_f8);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(local, self->unk628);
    BSGFxDisplayObjectScopedUpdate_dtor(local);
}
}   // namespace ns_HUDCrosshair_UpdateCrosshairAlpha

// @f4 0x140a24010
namespace ns_HUDCrosshair_UpdateSpreadReticleRadius {
// src: PDB 1.10.155
struct BSSceneGraph
{
    char pad_0000[0x15c];
    float fCurrentFOV;                      // 0x15c
};

// src: PDB 1.10.155
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140a24010
class BSFixedStringCS : public BSFixedString
{
};

class BSGFxObject
{
public:
    void SetMemberFloat(const char* memberName, float value);

    char pad_0000[8];
};

class AimModel
{
public:
    void GetFireConeRadiusExtents(float& fMaxRadius, float& fMinRadius) const;
    float GetFireConeRadius() const;
};

// src: PC_PDB_2019 0x140a24010
class HUDCrosshair
{
public:
    void UpdateSpreadReticleRadius();

private:
    char pad_0000[0x100];
    BSGFxObject CrosshairBase_mc;               // 0x100
    char pad_0108[0x600 - 0x108];
    BSFixedStringCS CurrentReticleState;        // 0x600
    NiPoint2 TopLeft;                           // 0x608
    NiPoint2 BottomRight;                       // 0x610
    float fScreenWidth;                         // 0x618
    float fMinRadius;                           // 0x61c
    float fMaxRadius;                           // 0x620
    float fOldRadius;                           // 0x624
};

extern const float real_3f800000;               // 1.0f
extern const char str_Standard[];              // "Standard"
extern const char str_requestedRadius[];              // "requestedRadius"
extern float RAD_TO_DEG_HUDCrosshair;                     // RAD_TO_DEG
extern BGSEquipIndex BGSEquipIndex_DEFAULT;             // BGSEquipIndex::DEFAULT
extern BSFixedStringCS StandardStr;           // the "Standard" reticle state name
extern unsigned S22_HUDCrosshair;                  // its initialization guard
extern BSSceneGraph* Main_spWorldRoot;             // Main::spWorldRoot's scene graph
extern Actor* pPlayer_2;                    // the player
extern unsigned BSGraphics_gState_uiBackBufferWidth;                  // BSGraphics::gState.uiBackBufferWidth

extern AimModel* Actor_GetAimModel(Actor* pActor, BGSEquipIndex equipIndex);
extern void BSFixedStringCS_ctor_char(BSFixedStringCS* pString, const char* pcName);
extern void atexit_nsFlashCrosshair_QCSStandard_StandardStr();

static inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// src: PC_PDB_2019 0x140a24010
void HUDCrosshair::UpdateSpreadReticleRadius()
{
    if ((S22_HUDCrosshair & 1) == 0)
    {
        S22_HUDCrosshair |= 1;
        BSFixedStringCS_ctor_char(&StandardStr, str_Standard);
        atexit(atexit_nsFlashCrosshair_QCSStandard_StandardStr);
    }

    if (this->CurrentReticleState.pData == StandardStr.pData)
    {
        float fDegreesPerPixel = (float)BSGraphics_gState_uiBackBufferWidth / Main_spWorldRoot->fCurrentFOV;

        float fminRadius = 0.0f;
        float fmaxRadius = 0.0f;

        AimModel* pAimModel = Actor_GetAimModel(pPlayer_2, BGSEquipIndex_DEFAULT);

        if (!pAimModel)
            return;

        pAimModel->GetFireConeRadiusExtents(fmaxRadius, fminRadius);

        fmaxRadius = fmaxRadius * (RAD_TO_DEG_HUDCrosshair * fDegreesPerPixel);
        fminRadius = fminRadius * (RAD_TO_DEG_HUDCrosshair * fDegreesPerPixel);

        float fRadius = pAimModel->GetFireConeRadius() * (RAD_TO_DEG_HUDCrosshair * fDegreesPerPixel);

        if (fRadius != this->fOldRadius)
        {
            float width = this->BottomRight.x - this->TopLeft.x;
            float k = real_3f800000 / this->fScreenWidth;
            this->fMinRadius = Lerp(this->TopLeft.x, width, k * fminRadius);
            this->fMaxRadius = Lerp(this->TopLeft.x, width, k * fmaxRadius);
            float fRequestedRadius = Lerp(this->TopLeft.x, width, k * fRadius);

            if (fRequestedRadius > this->fMaxRadius)
                fRequestedRadius = this->fMaxRadius;
            else if (fRequestedRadius < this->fMinRadius)
                fRequestedRadius = this->fMinRadius;

            this->CrosshairBase_mc.SetMemberFloat(str_requestedRadius, fRequestedRadius);

            this->fOldRadius = fRadius;
        }
    }
}
}   // namespace ns_HUDCrosshair_UpdateSpreadReticleRadius

// @f4 0x140a24200
namespace ns_HUDCrosshair_SetExtents {
class NiPoint2
{
public:
    float x;
    float y;
};

class HUDCrosshair
{
public:
    void SetExtents(float afMaxRadius, float afMinRadius);
    uint8_t unk000[0x608];
    NiPoint2 TopLeft;          // 608
    NiPoint2 BottomRight;      // 610
    float fScreenWidth;        // 618
    float fMinRadius;          // 61c
    float fMaxRadius;          // 620
};

inline float Lerp(float a, float b, float t) { return (b - a) * t + a; }

// src: PC_PDB_2019 0x140a24200
void HUDCrosshair::SetExtents(float afMaxRadius, float afMinRadius)
{
    float fMax = afMaxRadius / fScreenWidth;
    float fMin = afMinRadius / fScreenWidth;
    fMinRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMin);
    fMaxRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMax);
}
}   // namespace ns_HUDCrosshair_SetExtents
