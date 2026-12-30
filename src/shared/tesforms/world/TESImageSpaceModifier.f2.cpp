// Functions of shared/tesforms/world/TESImageSpaceModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14039a430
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
struct CameraMethods { void* base[51]; void (*Update)(NiAVObject*); };
struct NiAVObject { CameraMethods* methods; char state[0x98]; Projection view, projection; };
struct TESImageSpaceModifier {
    char form[0x20]; bool animated; float duration;
    char trackInfo[0xc0]; bool useTarget; Point center; char settings[0xc]; bool useFocusTarget; unsigned char flags;
    char data[0x1e];
    NiFloatInterpolator* hdr[9][2]; NiFloatInterpolator* unusedHdr[16]; NiFloatInterpolator* cinema[3][2]; NiFloatInterpolator* unusedCinema[2];
    NiFloatInterpolator *blur, *doubleVision, *tint, *fade, *radialStrength, *rampUp, *startRadius, *rampDown, *downStart;
    NiFloatInterpolator *focusStrength, *focusX, *focusY, *focusDistance, *focusRange, *focusRadius;
};
struct Effects {
    Tint fade; float blur, doubleVision, radialStrength, rampUp, startRadius, rampDown, downStart;
    Point center; float focusStrength; Point focus; float focusDistance, focusRange, flags, focusRadius;
};
extern const float TESImageSpaceModifier_fOpDefault[2];
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* ImageSpaceManager_pInstance;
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
void TESImageSpaceModifier_Apply(TESImageSpaceModifier* modifier, float elapsed, float weight, NiAVObject* camera) {
    if (modifier->animated) {
        elapsed /= modifier->duration;
        if (elapsed > 1.0f) elapsed = 1.0f;
        else if (elapsed < 0.0f) elapsed = 0.0f;
    } else elapsed = 0.0f;
    ImageLayer layers[2];
    for (int i = 0; i < 9; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            NiFloatInterpolator* track = modifier->hdr[i][layer];
            if (track) track->methods->FloatAt(track, elapsed, 0, &layers[layer].hdr[i]);
            else layers[layer].hdr[i] = TESImageSpaceModifier_fOpDefault[layer];
        }
    }
    for (int i = 0; i < 3; ++i) {
        for (int layer = 0; layer < 2; ++layer) {
            NiFloatInterpolator* track = modifier->cinema[i][layer];
            if (track) track->methods->FloatAt(track, elapsed, 0, &layers[layer].cinema[i]);
            else layers[layer].cinema[i] = TESImageSpaceModifier_fOpDefault[layer];
        }
    }
    Color color = {0.0f, 0.0f, 0.0f, 0.0f};
    Effects effects;
    SampleTint(modifier->tint, elapsed, weight, color, layers[0].tint);
    SampleTint(modifier->fade, elapsed, weight, color, effects.fade);
    float blur, doubleVision, radialStrength, rampUp, startRadius, rampDown, downStart;
    float focusStrength, focusX, focusY, focusDistance, focusRange, focusRadius;
    NiFloatInterpolator::Sample(modifier->blur, elapsed, blur);
    NiFloatInterpolator::Sample(modifier->doubleVision, elapsed, doubleVision);
    NiFloatInterpolator::Sample(modifier->radialStrength, elapsed, radialStrength);
    NiFloatInterpolator::Sample(modifier->rampUp, elapsed, rampUp);
    NiFloatInterpolator::Sample(modifier->startRadius, elapsed, startRadius);
    NiFloatInterpolator::Sample(modifier->rampDown, elapsed, rampDown);
    NiFloatInterpolator::Sample(modifier->downStart, elapsed, downStart);
    NiFloatInterpolator::Sample(modifier->focusStrength, elapsed, focusStrength);
    NiFloatInterpolator::Sample(modifier->focusX, elapsed, focusX);
    NiFloatInterpolator::Sample(modifier->focusY, elapsed, focusY);
    NiFloatInterpolator::Sample(modifier->focusDistance, elapsed, focusDistance);
    NiFloatInterpolator::Sample(modifier->focusRange, elapsed, focusRange);
    NiFloatInterpolator::Sample(modifier->focusRadius, elapsed, focusRadius);
    blur *= weight;
    if (blur > 7.0f) blur = 7.0f;
    else if (blur < 0.0f) blur = 0.0f;
    effects.blur = blur;
    effects.doubleVision = doubleVision * weight;
    Point center = modifier->center;
    if (modifier->useTarget && camera) {
        camera->methods->Update(camera);
        ImageSpaceManager_GetRadialBlurCenterFromWorldBound(&camera->projection, &center);
    } else if (modifier->useTarget) {
        Point middle = {0.5f, 0.5f};
        center = middle;
    }
    effects.radialStrength = radialStrength * weight;
    effects.rampUp = rampUp;
    effects.startRadius = startRadius;
    effects.rampDown = rampDown;
    effects.downStart = downStart;
    effects.center.x = center.x;
    effects.center.y = center.y;
    Point focus = {focusX, focusY};
    center = focus;
    if (modifier->useFocusTarget && camera) {
        camera->methods->Update(camera);
        Projection& p = camera->projection;
        if ((p.position[0] != NiPoint3_ZERO || p.position[1] != NiPoint3_ZERO_y || p.position[2] != NiPoint3_ZERO_z)
            && p.scale != 0.0f && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)) ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(&p, &center);
        else ImageSpaceManager_GetDepthOfFieldParamsFromPoint(&camera->view, &center);
    } else if (modifier->useFocusTarget) {
        Point bottom = {0.0f, 1.0f};
        center = bottom;
        focusStrength = 0.0f;
    }
    effects.focusStrength = focusStrength * weight;
    effects.flags = static_cast<float>(modifier->flags);
    effects.focus.x = center.x;
    effects.focus.y = center.y;
    effects.focusDistance = focusDistance;
    effects.focusRange = focusRange;
    effects.focusRadius = focusRadius;
    ImageSpaceManager_ApplyModifier(ImageSpaceManager_pInstance, &layers[0], &layers[1], &effects, weight);
}

// @f4 0x14039be20
extern "C" bool NiColorA_operator_eq(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3])
    {
        return true;
    }
    return false;
}
