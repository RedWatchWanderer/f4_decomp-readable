// Functions of bsshader/ImageSpaceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <math.h>
#include <emmintrin.h>

// @f4 0x1427dac90
namespace ns_ImageSpaceManager_RestoreEOFData {
extern char PushedData[];

// Copies the shared settings at 0x146722150 into the object, flagging it when the value at +0x10c is positive.
void ImageSpaceManager_RestoreEOFData(char* object)
{
    memcpy_s(object + 0x80, 0xb0, PushedData, 0xb0);
    if (*reinterpret_cast<float*>(object + 0x10c) > 0.0f) {
        object[0x1b6] = 1;
    }
}
}   // namespace ns_ImageSpaceManager_RestoreEOFData

// @f4 0x1427dace0
namespace ns_ImageSpaceManager_ApplyModifier {
struct Settings {
    char pad00[0x34];
    float strength;  // 34
};
struct Object {
    char pad00[0x80];
    char block[0x136];  // 80
    bool active;        // 1B6
};
void ImageSpaceData_ApplyBaseModifier(void* block, void* a, void* b, float d);
void ImageSpaceData_ApplyModifierData(void* block, Settings* settings);

// Fills the block at +0x80 (ImageSpaceData_ApplyBaseModifier, ImageSpaceData_ApplyModifierData), flagging the object when the settings' strength is positive.
void ImageSpaceManager_ApplyModifier(Object* object, void* a, void* b, Settings* settings, float d)
{
    ImageSpaceData_ApplyBaseModifier(object->block, a, b, d);
    ImageSpaceData_ApplyModifierData(object->block, settings);
    if (settings->strength > 0.0f) {
        object->active = true;
    }
}
}   // namespace ns_ImageSpaceManager_ApplyModifier

// @f4 0x1427daf70
namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromPoint {
struct NiPoint2  // src: PDB 1.10.155
{
    float x;
    float y;
};

struct Camera  // src: PDB 1.10.155
{
    char pad[0xa0];
    NiPoint3 worldTranslation;
};

extern "C" Camera* BSShaderManager_spCamera;

// ImageSpaceManager::GetDepthOfFieldParamsFromPoint  // src: PDB 1.10.155
void ImageSpaceManager_GetDepthOfFieldParamsFromPoint(const NiPoint3* aWorldPoint, NiPoint2* aParams)
{
    Camera* camera = BSShaderManager_spCamera;
    float dx = aWorldPoint->x - camera->worldTranslation.x;
    float dy = aWorldPoint->y - camera->worldTranslation.y;
    float dz = aWorldPoint->z - camera->worldTranslation.z;
    aParams->x = sqrt(dy * dy + dx * dx + dz * dz);
}
}   // namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromPoint

// @f4 0x1427dafc0
namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound {
struct Vec3
{
    float x, y, z;
};

struct Camera
{
    char pad0[0xa0];
    Vec3 pos;        // +0xa0
};

extern "C" Camera *BSShaderManager_spCamera;

// src: reasoned (distance from the camera position, written out)
float ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(Vec3 *point, float *out)
{
    Vec3 p = *point;
    Vec3 c = BSShaderManager_spCamera->pos;

    float dy = p.y - c.y;
    float dx = p.x - c.x;
    float dz = p.z - c.z;

    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;

    *out = sqrtf(sum);
    return *out;
}
}   // namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound
