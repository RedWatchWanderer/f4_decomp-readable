// Functions of bsshader/shaders/BSBloodSplatterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/BSBloodSplatterShader.h"

// @f4 0x1428334b0  bsshader/shaders/BSBloodSplatterShader.cpp:233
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
struct NiCamera {
    char node[0x70];
    Point m_kWorld;
    char transform[0x24];
    Point m_kWorld_m_Translate;
};
struct LightState {
    char settings[0x218];
    Point position;
};
struct ScreenPoint { float x, y, z, radius; };
struct Query { char state[16]; int iRenderTarget; };

extern LightState* BSShaderManager_St;
extern Point NiPoint3_ZERO;
extern float BSBloodSplatterShader_fAlpha;
extern ScreenPoint BSBloodSplatterShader_LightLoc;
extern Query ImageSpaceEffectHDR_spAdaptedLight;
extern unsigned BSBloodSplatterShader_iAdaptedLightRenderTarget;
extern unsigned ImageSpaceTexture_GetRenderTarget(Query*);
extern bool NiCamera_WorldPtToScreenPt3(NiCamera*, const Point&, float&, float&, float&, float);

void BSBloodSplatterShader::ComputeScreenSpaceLightLoc(NiCamera* apCamera) {
    Point loc = BSShaderManager_St->position;
    BSBloodSplatterShader_fAlpha = 0.0f;
    if (loc == NiPoint3_ZERO) {
        BSBloodSplatterShader_LightLoc.x = 0;
        BSBloodSplatterShader_LightLoc.y = 0;
        BSBloodSplatterShader_LightLoc.z = 0;
        BSBloodSplatterShader_LightLoc.radius = 0.1f;
    } else {
        Point worlddir;
        worlddir.x = apCamera->m_kWorld.x;
        worlddir.y = apCamera->m_kWorld.y;
        worlddir.z = apCamera->m_kWorld.z;
        Point lightvect = { loc.x - apCamera->m_kWorld_m_Translate.x, loc.y - apCamera->m_kWorld_m_Translate.y, loc.z - apCamera->m_kWorld_m_Translate.z };
        worlddir.normalize();
        lightvect.normalize();
        BSBloodSplatterShader_fAlpha = lightvect.x * worlddir.x + lightvect.y * worlddir.y + lightvect.z * worlddir.z;
        float fx, fy, fz;
        if (NiCamera_WorldPtToScreenPt3(apCamera, loc, fx, fy, fz, 1e-5f)) {
            if (fx < 0.0f) fx = 0.0f;
            else if (fx > 1.0f) fx = 1.0f;
            if (fy < 0.0f) fy = 0.0f;
            else if (fy > 1.0f) fy = 1.0f;
            BSBloodSplatterShader_LightLoc.x = 2.0f * fx - 1.0f;
            BSBloodSplatterShader_LightLoc.y = 2.0f * fy - 1.0f;
            BSBloodSplatterShader_LightLoc.z = fz;
            BSBloodSplatterShader_LightLoc.radius = 0.1f;
        } else {
            BSBloodSplatterShader_LightLoc.x = 0;
            BSBloodSplatterShader_LightLoc.y = 0;
            BSBloodSplatterShader_LightLoc.z = 0;
            BSBloodSplatterShader_LightLoc.radius = 0.1f;
        }
    }
    BSBloodSplatterShader_iAdaptedLightRenderTarget = ImageSpaceEffectHDR_spAdaptedLight.iRenderTarget >= 0 ? ImageSpaceTexture_GetRenderTarget(&ImageSpaceEffectHDR_spAdaptedLight) : 0;
}
