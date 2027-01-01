// Functions of game/interface/hud/HUDComponentBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a22b10  game/interface/hud/HUDComponentBase.cpp:85
extern float appTimer_fRealTimeDelta;

struct HUDComponentBase
{
    virtual void unk00();
    virtual void AppendShaderFXInfos();
    virtual void ProcessHUDMessage();
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode();
    virtual void SetColor();
    virtual bool CanBeVisible();

    uint8_t unk08Bytes[0xe0];
    float fFadePerSecond;
    uint32_t eFadeState;
};

struct Solver
{
    uint8_t unk00[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(Solver* solver, HUDComponentBase* object);
float BSGFxDisplayObjectScopedUpdate_ModifyAlpha(Solver* solver, float value);
void BSGFxDisplayObjectScopedUpdate_dtor(Solver* solver);

void HUDComponentBase_UpdateDisplayObject(HUDComponentBase* object)
{
    uint32_t state = object->eFadeState;
    if (state - 2 <= 1)
    {
        Solver displayUpdater;
        float fadePerFrame = appTimer_fRealTimeDelta * object->fFadePerSecond;
        bool bFadingIn = (state == 2);
        float signedValue = (bFadingIn ? 1.0f : -1.0f) * fadePerFrame;
        BSGFxDisplayObjectScopedUpdate_ctor(&displayUpdater, object);
        float resultAlpha = BSGFxDisplayObjectScopedUpdate_ModifyAlpha(&displayUpdater, signedValue);
        if (signedValue > 0.0f ? resultAlpha == 100.0f : resultAlpha == 0.0f)
            object->eFadeState = bFadingIn ? 0 : 1;
        BSGFxDisplayObjectScopedUpdate_dtor(&displayUpdater);
    }
    if (object->CanBeVisible())
    {
        if (object->eFadeState != 0)
            object->eFadeState = 2;
    }
    else
    {
        if (object->eFadeState != 1)
            object->eFadeState = 3;
    }
}
