// Functions of Umbra/ImpReceiverMaskBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>
#include <string.h>
#include <new>

// @f4 0x1428aefa0
namespace ns_Umbra_ImpReceiverMaskBuffer_getWidth {
int Umbra_ImpReceiverMaskBuffer_getWidth(void* self) { return 128; }
}   // namespace ns_Umbra_ImpReceiverMaskBuffer_getWidth

// @f4 0x1428af2b0
namespace ns_Umbra_ImpReceiverMaskBuffer_init {
namespace Umbra
{
    struct Matrix4x4 { float m[16]; };
    struct Vector3 { float x, y, z; };
    struct Vector4 { float x, y, z, w; };
    struct Frustum
    {
        float left, right, top, bottom, nearPlane, farPlane; // order from setFrustum
        int uiUnknown18; // meaning unknown
    };

    // Member names inferred from the camera constructors and setters.
    struct ImpCameraTransform
    {
        Matrix4x4 worldToClip;
        Vector4 clipPlanes[16];
        Vector3 position;
        int clipPlaneCount;
        int depthRange;
        Matrix4x4 worldToCamera;
        Frustum frustum;
        int matrixFormat;
        bool hasFrustum;
    };
}

// src: reasoned; copies a buffer and initializes its camera from a world-to-clip matrix.
void CopyBufferAndSetCameraMatrix(unsigned char* destination, const void* source, const Umbra::Matrix4x4& matrix)
{
    const size_t bufferSize = 0x8000;
    memcpy(destination, source, bufferSize);

    const Umbra::Vector3 origin = { 0.0f, 0.0f, 0.0f };
    unsigned char* storage = destination + bufferSize;
    Umbra::ImpCameraTransform* camera = storage ?
        reinterpret_cast<Umbra::ImpCameraTransform*>((uintptr_t(storage) + 3) & ~uintptr_t(3)) : 0;
    for (int i = 0; i < 16; ++i)
        camera->worldToClip.m[i] = matrix.m[i];
    camera->position = origin;
    camera->hasFrustum = false;
    camera->depthRange = 0;
}
}   // namespace ns_Umbra_ImpReceiverMaskBuffer_init
