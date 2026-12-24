// Functions of bsshader/shaders/BSBloodSplatterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1428334b0
namespace ns_BSBloodSplatterShader_ComputeScreenSpaceLightLoc {
struct Point {
    float x, y, z;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y && z == other.z;
    }
    void normalize() {
        float length = sqrtf(x * x + y * y + z * z);
        if (length > 1e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
    }
};
struct Camera {
    char node[0x70];
    Point forward;
    char transform[0x24];
    Point position;
};
struct LightState {
    char settings[0x218];
    Point position;
};
struct ScreenPoint { float x, y, z, radius; };
struct Query { char state[16]; int index; };

extern LightState* BSShaderManager_St;
extern Point NiPoint3_ZERO_2;
extern float BSBloodSplatterShader_fAlpha;
extern ScreenPoint BSBloodSplatterShader_LightLoc;
extern Query ImageSpaceEffectHDR_spAdaptedLight;
extern unsigned BSBloodSplatterShader_iAdaptedLightRenderTarget;
extern unsigned ImageSpaceTexture_GetRenderTarget(Query*);
extern bool NiCamera_WorldPtToScreenPt3_NiPoint3_float_float_float_float(Camera*, const Point&, float&, float&, float&, float);

void BSBloodSplatterShader_ComputeScreenSpaceLightLoc(Camera* camera) {
    Point light = BSShaderManager_St->position;
    BSBloodSplatterShader_fAlpha = 0.0f;
    if (light == NiPoint3_ZERO_2) {
        BSBloodSplatterShader_LightLoc.x = 0;
        BSBloodSplatterShader_LightLoc.y = 0;
        BSBloodSplatterShader_LightLoc.z = 0;
        BSBloodSplatterShader_LightLoc.radius = 0.1f;
    } else {
        Point forward;
        forward.x = camera->forward.x;
        forward.y = camera->forward.y;
        forward.z = camera->forward.z;
        Point direction = { light.x - camera->position.x, light.y - camera->position.y, light.z - camera->position.z };
        forward.normalize();
        direction.normalize();
        BSBloodSplatterShader_fAlpha = direction.x * forward.x + direction.y * forward.y + direction.z * forward.z;
        float x, y, z;
        if (NiCamera_WorldPtToScreenPt3_NiPoint3_float_float_float_float(camera, light, x, y, z, 1e-5f)) {
            if (x < 0.0f) x = 0.0f;
            else if (x > 1.0f) x = 1.0f;
            if (y < 0.0f) y = 0.0f;
            else if (y > 1.0f) y = 1.0f;
            BSBloodSplatterShader_LightLoc.x = 2.0f * x - 1.0f;
            BSBloodSplatterShader_LightLoc.y = 2.0f * y - 1.0f;
            BSBloodSplatterShader_LightLoc.z = z;
            BSBloodSplatterShader_LightLoc.radius = 0.1f;
        } else {
            BSBloodSplatterShader_LightLoc.x = 0;
            BSBloodSplatterShader_LightLoc.y = 0;
            BSBloodSplatterShader_LightLoc.z = 0;
            BSBloodSplatterShader_LightLoc.radius = 0.1f;
        }
    }
    BSBloodSplatterShader_iAdaptedLightRenderTarget = ImageSpaceEffectHDR_spAdaptedLight.index >= 0 ? ImageSpaceTexture_GetRenderTarget(&ImageSpaceEffectHDR_spAdaptedLight) : 0;
}
}   // namespace ns_BSBloodSplatterShader_ComputeScreenSpaceLightLoc
