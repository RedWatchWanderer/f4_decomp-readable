// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x141297120
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_AdvanceMovie {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" {
struct tagPOINT { long x; long y; };
__declspec(dllimport) int __stdcall GetCursorPos(tagPOINT *);
__declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}

namespace BSStringPool { class Entry; }
class BSFixedStringCS {
public:
    unsigned int QLength() const;
    const char *QString() const;
    BSStringPool::Entry *pData;
};

class NiPoint2 {
public:
    NiPoint2(float fX, float fY) { x = fX; y = fY; }
    float x;
    float y;
};

class TESModel : public BaseFormComponent {
public:
    virtual ~TESModel();
    virtual const char *GetModel() const;
    char modelState[0x28];
};

class BGSTransform : public TESForm {
public:
    struct TransformData {
        NiPoint3 Position;
        NiPoint3 Rotation;
        float fScale;
        float MinZoom;
        float MaxZoom;
    };
    TransformData Data;
};

extern const NiPoint3 NiPoint3_ZERO_2;   // NiPoint3::ZERO

class TESBoundObject;
class TESLoadScreen : public TESForm {
public:
    struct LoadNIFData {
        TESBoundObject *pLoadNIF;
        short sRotationMin;
        short sRotationMax;
        TESModel Model;
        BGSTransform *pTransform;
        float fMinZoom;
        float fMaxZoom;
    };

    const TESModel *GetLoadNIF() const;

    const BGSTransform *GetTransform() const { return pLoadNIFData ? pLoadNIFData->pTransform : 0; }
    float GetMinZoom() const { return pLoadNIFData ? pLoadNIFData->fMinZoom : -1.0f; }
    float GetMaxZoom() const { return pLoadNIFData ? pLoadNIFData->fMaxZoom : 1.0f; }
    const TESModel *GetModelOverride() const { return pLoadNIFData ? &pLoadNIFData->Model : 0; }
    float GetMinRotation() const { return pLoadNIFData ? (float)pLoadNIFData->sRotationMin : -180.0f; }
    float GetMaxRotation() const { return pLoadNIFData ? (float)pLoadNIFData->sRotationMax : 180.0f; }
    bool GetAllowRotation() const { return !((iFormFlags >> 15) & 1); }

    void *Conditions;
    LoadNIFData *pLoadNIFData;
};

class IMenu {
public:
    virtual ~IMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    char menuState[0xd8];
};
class GameMenuBase : public IMenu {
public:
    virtual ~GameMenuBase();
};

class BGSLocation;
class LoadingMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    void InitModel();
    void SetForegroundModel(const TESModel *, float, NiPoint3, NiPoint3, const char *, float, float);
    void RotateModel(float afDelta);
    void UpdateSounds(unsigned __int64 aTime, bool aAutoRotating);
    void AdjustZoom(float aDelta);
    void AdjustPan(const NiPoint2 &arDelta);
    void ToggleHoloMode();

    BGSLocation *pLoadLocation;             // 0xe0
    TESLoadScreen *pArtScreen;              // 0xe8
    char loadState[0xb0];                   // 0xf0
    float fModelMinAggregateRotation;       // 0x1a0
    float fModelMaxAggregateRotation;       // 0x1a4
    float fFrameTimeDelta;                  // 0x1a8
    float CurrentZoom;                      // 0x1ac
    float MinZoom;                          // 0x1b0
    float MaxZoom;                          // 0x1b4
    char panState[0x58];                    // 0x1b8
    unsigned __int64 LastAdvanceMovieTime;  // 0x210
    unsigned __int64 LastUserInteractTime;  // 0x218
    char soundState[0x4c];                  // 0x220
    unsigned int NumFrames;                 // 0x26c
    bool bLoadingIntoInterior;              // 0x270
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;                     // 0x274
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;                  // 0x278
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;     // 0x27c
    bool ModelRequested;
    bool PCKeysDebounced;                   // 0x27e
};

extern bool ImageSpaceEffectModMenu_UsePowerArmorColor;
extern Setting fLoadingModel_DefaultSpinRate_2;   // auto rotate speed
extern Setting uLoadingModel_DelayBeforeAutoSpin_2;   // idle time before auto rotate
extern Setting fLoadingModel_MouseToRotateSpeed_2;   // mouse rotate speed
extern Setting fLoadingModel_MouseToZoomSpeed_2;   // mouse zoom speed
extern Setting fLoadingModel_KeyToPanSpeed_2;   // key pan speed
extern tagPOINT prevCursorPos;  // last cursor position
extern bool vatsButtonWasPressed;      // holo key was down
extern BSFixedStringCS nsLoadingMenu_strForwardPCKey, nsLoadingMenu_strBackPCKey, nsLoadingMenu_strStrafeLeftPCKey, nsLoadingMenu_strStrafeRightPCKey, nsLoadingMenu_strVATSPCKey;

// src: PC_PDB_2019 0x141297120
void LoadingMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    InitModel();
    fFrameTimeDelta = afTimeDelta;
    ImageSpaceEffectModMenu_UsePowerArmorColor = false;
    if (pArtScreen) {
        const BGSTransform *transform = pArtScreen->GetTransform();
        NiPoint3 rotation = transform ? transform->Data.Rotation : NiPoint3_ZERO_2;
        NiPoint3 translation = transform ? transform->Data.Position : NiPoint3_ZERO_2;
        float scale = transform ? transform->Data.fScale : 1.0f;
        MinZoom = pArtScreen->GetMinZoom();
        MaxZoom = pArtScreen->GetMaxZoom();
        const char *model = pArtScreen->GetModelOverride() ? pArtScreen->GetModelOverride()->GetModel() : "";
        SetForegroundModel(pArtScreen->GetLoadNIF(), scale, rotation, translation, model,
                           pArtScreen->GetMinRotation(), pArtScreen->GetMaxRotation());
        AllowRotation = pArtScreen->GetAllowRotation();
        fModelMinAggregateRotation = pArtScreen->GetMinRotation();
        fModelMaxAggregateRotation = pArtScreen->GetMaxRotation();
        pArtScreen = 0;
    }
    if (AllowRotation && AutoRotate) {
        RotateModel(-(fLoadingModel_DefaultSpinRate_2.uValue.f * afTimeDelta * (AutoRotateInvert ? -1.0f : 1.0f)));
    } else if (auiTime - LastUserInteractTime > uLoadingModel_DelayBeforeAutoSpin_2.uValue.u) {
        AutoRotate = true;
    }
    LastAdvanceMovieTime = auiTime;
    UpdateSounds(auiTime, AutoRotate);
    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (NumFrames++ == 1) {
        LeftStickReady = !LeftStickWasPreviouslyActive;
        RightStickReady = !RightStickWasPreviouslyActive;
    }
    tagPOINT cursorPos;
    GetCursorPos(&cursorPos);
    if (prevCursorPos.x != cursorPos.x || prevCursorPos.y != cursorPos.y) {
        if (GetAsyncKeyState(1)) {
            RotateModel(-((float)(cursorPos.x - prevCursorPos.x) * afTimeDelta * fLoadingModel_MouseToRotateSpeed_2.uValue.f));
            LastUserInteractTime = auiTime;
            int zoomDelta = cursorPos.y - prevCursorPos.y;
            AutoRotate = false;
            AdjustZoom((float)zoomDelta * afTimeDelta * fLoadingModel_MouseToZoomSpeed_2.uValue.f);
        }
        prevCursorPos = cursorPos;
    }
    bool keyDown = false;
    if (!PCKeysDebounced && nsLoadingMenu_strForwardPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strForwardPCKey.QString())) {
        AdjustPan(NiPoint2(0.0f, fLoadingModel_KeyToPanSpeed_2.uValue.f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strBackPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strBackPCKey.QString())) {
        AdjustPan(NiPoint2(0.0f, -fLoadingModel_KeyToPanSpeed_2.uValue.f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strStrafeLeftPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strStrafeLeftPCKey.QString())) {
        AdjustPan(NiPoint2(-fLoadingModel_KeyToPanSpeed_2.uValue.f, 0.0f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strStrafeRightPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strStrafeRightPCKey.QString())) {
        AdjustPan(NiPoint2(fLoadingModel_KeyToPanSpeed_2.uValue.f, 0.0f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strVATSPCKey.QLength()) {
        keyDown = GetAsyncKeyState(*nsLoadingMenu_strVATSPCKey.QString()) != 0;
        if (vatsButtonWasPressed && !keyDown)
            ToggleHoloMode();
        vatsButtonWasPressed = keyDown;
    } else if (!keyDown) {
        PCKeysDebounced = false;
    }
}
}   // namespace ns_LoadingMenu_AdvanceMovie
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
