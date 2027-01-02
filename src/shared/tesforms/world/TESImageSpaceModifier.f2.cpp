// Functions of shared/tesforms/world/TESImageSpaceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "shared/bscoremath.h"

// @f4 0x14039a430  shared/tesforms/world/TESImageSpaceModifier.cpp:513
struct Color { float r, g, b, a;  };
struct Tint { float amount, r, g, b; };
struct Point { float x, y; };
struct ImageParameters {
    float hdr[9], cinema[3];
    Tint tint;
    float depthOfField[6];
};
void ImageSpaceBaseData_ctor(ImageParameters*);
struct ImageLayer : ImageParameters {
    ImageLayer() { ImageSpaceBaseData_ctor(this); }
};
struct NiFloatInterpolator;
struct TrackMethods {
    void* base[41];
    bool (*ColorAt)(NiFloatInterpolator*, float, void*, Color*);
    void* other[2];
    bool (*FloatAt)(NiFloatInterpolator*, float, void*, float*);
};
struct NiFloatInterpolator {
    TrackMethods* methods;
    static void Sample(NiFloatInterpolator* track, float time, float& value) {
        if (track) track->methods->FloatAt(track, time, 0, &value);
        else value = 0.0f;
    }
};
struct Projection { float position[3], scale; };
struct NiAVObject;
struct CameraMethods { void* base[51]; void (*UpdateWorldBound)(NiAVObject*); };
struct NiAVObject { CameraMethods* methods; char state[0x98]; Projection view, m_kWorldBound; };
struct TESImageSpaceModifier {
    char form[0x20]; bool Data_bAnimatable; float Data_fDuration;
    char trackInfo[0xc0]; bool Data_bUseTargetForRadialBlur; Point Data_RadialBlurCenter; char settings[0xc]; bool Data_bUseTargetForDepthOfField; unsigned char Data_ucDepthOfFieldMode;
    char data[0x1e];
    NiFloatInterpolator* hdr[9][2]; NiFloatInterpolator* unusedHdr[16]; NiFloatInterpolator* cinema[3][2]; NiFloatInterpolator* unusedCinema[2];
    NiFloatInterpolator *BlurInterpolator, *DoubleInterpolator, *tint, *fade, *RadialBlurStrengthInterpolator, *RadialBlurRampupInterpolator, *RadialBlurStartInterpolator, *RadialBlurRampDownInterpolator, *RadialBlurDownStartInterpolator;
    NiFloatInterpolator *DepthOfFieldStrengthInterpolator, *DepthOfFieldDistanceInterpolator, *DepthOfFieldRangeInterpolator, *DepthOfFieldVignetteRadiusInterpolator, *DepthOfFieldVignetteStrengthInterpolator, *MotionBlurStrengthInterpolator;
    void Apply(float afAge, float afStrength, NiAVObject* apTarget);
};
struct Effects {
    Tint fade; float blur, doubleVision, radialStrength, rampUp, startRadius, rampDown, downStart;
    Point center; float focusStrength; Point focus; float focusDistance, focusRange, flags, focusRadius;
};
extern const float TESImageSpaceModifier_fOpDefault[2];
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
class ImageSpaceManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
bool PlayerCamera_QCameraEquals(void*, unsigned);
void ImageSpaceManager_GetRadialBlurCenterFromWorldBound(Projection*, Point*);
void ImageSpaceManager_GetDepthOfFieldParamsFromPoint(Projection*, Point*);
void ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(Projection*, Point*);
void ImageSpaceManager_ApplyModifier(void*, ImageParameters*, ImageParameters*, Effects*, float);

inline void SampleTint(NiFloatInterpolator* track, float time, float weight, Color& color, Tint& tint) {
    if (track) track->methods->ColorAt(track, time, 0, &color);
    else {
        color.r = 1.0f;
        color.g = 1.0f;
        color.b = 1.0f;
        color.a = 0.0f;
    }
    color.a *= weight;
    if (color.a > 1.0f) color.a = 1.0f;
    else if (color.a < 0.0f) color.a = 0.0f;
    tint.amount = color.a;
    tint.r = color.r;
    tint.g = color.g;
    tint.b = color.b;
}

// Samples the two image-space modifier layers and applies their weighted camera effects.
// src: reasoned from the HDR, tint, radial blur and focus tracks
void TESImageSpaceModifier::Apply(float afAge, float afStrength, NiAVObject* apTarget) {
    if (Data_bAnimatable) {
        afAge /= Data_fDuration;
        if (afAge > 1.0f) afAge = 1.0f;
        else if (afAge < 0.0f) afAge = 0.0f;
    } else afAge = 0.0f;
    ImageLayer kbaseData[2];
    for (int i = 0; i < 9; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            NiFloatInterpolator* track = hdr[i][layer];
            if (track) track->methods->FloatAt(track, afAge, 0, &kbaseData[layer].hdr[i]);
            else kbaseData[layer].hdr[i] = TESImageSpaceModifier_fOpDefault[layer];
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            NiFloatInterpolator* track = cinema[i][layer];
            if (track) track->methods->FloatAt(track, afAge, 0, &kbaseData[layer].cinema[i]);
            else kbaseData[layer].cinema[i] = TESImageSpaceModifier_fOpDefault[layer];
        }
    }
    Color colval = {0.0f, 0.0f, 0.0f, 0.0f};
    Effects kmodData;
    SampleTint(tint, afAge, afStrength, colval, kbaseData[0].tint);
    SampleTint(fade, afAge, afStrength, colval, kmodData.fade);
    float fblurval, fdoubleval, fradialblurstr, fradialblurrampup, fradialblurstart, fradialblurrampdown, fradialblurdownstart;
    float fdofstrength, fdofdistance, fdofrange, fdofvignetteradius, fdofvignettestrength, fmbstr;
    NiFloatInterpolator::Sample(this->BlurInterpolator, afAge, fblurval);
    NiFloatInterpolator::Sample(this->DoubleInterpolator, afAge, fdoubleval);
    NiFloatInterpolator::Sample(this->RadialBlurStrengthInterpolator, afAge, fradialblurstr);
    NiFloatInterpolator::Sample(this->RadialBlurRampupInterpolator, afAge, fradialblurrampup);
    NiFloatInterpolator::Sample(this->RadialBlurStartInterpolator, afAge, fradialblurstart);
    NiFloatInterpolator::Sample(this->RadialBlurRampDownInterpolator, afAge, fradialblurrampdown);
    NiFloatInterpolator::Sample(this->RadialBlurDownStartInterpolator, afAge, fradialblurdownstart);
    NiFloatInterpolator::Sample(this->DepthOfFieldStrengthInterpolator, afAge, fdofstrength);
    NiFloatInterpolator::Sample(this->DepthOfFieldDistanceInterpolator, afAge, fdofdistance);
    NiFloatInterpolator::Sample(this->DepthOfFieldRangeInterpolator, afAge, fdofrange);
    NiFloatInterpolator::Sample(this->DepthOfFieldVignetteRadiusInterpolator, afAge, fdofvignetteradius);
    NiFloatInterpolator::Sample(this->DepthOfFieldVignetteStrengthInterpolator, afAge, fdofvignettestrength);
    NiFloatInterpolator::Sample(this->MotionBlurStrengthInterpolator, afAge, fmbstr);
    fblurval *= afStrength;
    BSClamp(fblurval, 0.0f, 7.0f);
    kmodData.blur = fblurval;
    kmodData.doubleVision = fdoubleval * afStrength;
    Point kcenter = this->Data_RadialBlurCenter;
    if (Data_bUseTargetForRadialBlur && apTarget) {
        apTarget->methods->UpdateWorldBound(apTarget);
        ImageSpaceManager_GetRadialBlurCenterFromWorldBound(&apTarget->m_kWorldBound, &kcenter);
    } else if (Data_bUseTargetForRadialBlur) {
        Point middle = {0.5f, 0.5f};
        kcenter = middle;
    }
    kmodData.radialStrength = fradialblurstr * afStrength;
    kmodData.rampUp = fradialblurrampup;
    kmodData.startRadius = fradialblurstart;
    kmodData.rampDown = fradialblurrampdown;
    kmodData.downStart = fradialblurdownstart;
    kmodData.center.x = kcenter.x;
    kmodData.center.y = kcenter.y;
    Point focus = {fdofdistance, fdofrange};
    kcenter = focus;
    if (Data_bUseTargetForDepthOfField && apTarget) {
        apTarget->methods->UpdateWorldBound(apTarget);
        Projection& p = apTarget->m_kWorldBound;
        if ((p.position[0] != NiPoint3_ZERO || p.position[1] != NiPoint3_ZERO_y || p.position[2] != NiPoint3_ZERO_z)
            && p.scale != 0.0f && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)) ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(&p, &kcenter);
        else ImageSpaceManager_GetDepthOfFieldParamsFromPoint(&apTarget->view, &kcenter);
    } else if (Data_bUseTargetForDepthOfField) {
        Point bottom = {0.0f, 1.0f};
        kcenter = bottom;
        fdofstrength = 0.0f;
    }
    kmodData.focusStrength = fdofstrength * afStrength;
    kmodData.flags = static_cast<float>(Data_ucDepthOfFieldMode);
    kmodData.focus.x = kcenter.x;
    kmodData.focus.y = kcenter.y;
    kmodData.focusDistance = fdofvignetteradius;
    kmodData.focusRange = fdofvignettestrength;
    kmodData.focusRadius = fmbstr;
    ImageSpaceManager_ApplyModifier(ImageSpaceManager_pInstance, &kbaseData[0], &kbaseData[1], &kmodData, afStrength);
}

// @f4 0x14039be20  gamebryo/corelibs/nimain/NiColor.inl:178
extern "C" bool NiColorA_operator_eq(const NiColorA* self, const NiColorA* c)
{
    if (self->r == c->r &&
        self->g == c->g &&
        self->b == c->b &&
        self->a == c->a)
    {
        return true;
    }
    return false;
}
