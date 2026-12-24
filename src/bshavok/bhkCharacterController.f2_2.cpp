// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x141d99310
namespace ns_bhkCharacterController_GetFallDistance {
// src: reasoned - clamps a sensor range against a bounds component.


struct Vtbl;

struct Obj
{
    Vtbl* m_vtbl;
    char m_pad[0x328 - 8];
    float m_range;
};

struct Vtbl
{
    void* m_unused[0x33];
    void (*m_getBounds)(Obj* self, __m128* out, bool flag);
};

extern "C" __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_bhkCharacterController[4];
extern "C" const float fHk2BSScaleSC_bhkCharacterController;

float bhkCharacterController_GetFallDistance(Obj* self)
{
    if (0.0f == self->m_range)
        return 0.0f;

    __m128 bounds;
    self->m_vtbl->m_getBounds(self, &bounds, true);

    __m128 v = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_16_bhkCharacterController), bounds);
    v = _mm_or_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 3, 2)), v);
    v = _mm_or_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)), v);

    float result = self->m_range - _mm_cvtss_f32(v) * fHk2BSScaleSC_bhkCharacterController;

    if (result > 0.0f)
        return result;

    return 0.0f;
}
}   // namespace ns_bhkCharacterController_GetFallDistance

// @f4 0x141d997a0
namespace ns_bhkCharacterController_UpdateLODDistance {
// The world bounding sphere of a scene graph object.
struct NiBound
{
    NiPoint3 center;
    float radius;
};

class NiAVObject
{
public:
    char m_pad[0xb0];
    NiBound worldBound;  // +0xb0
};

// Holds the distance from a point to the edge of an object's bound.
class BoundDistanceTracker
{
public:
    void UpdateDistance(const NiPoint3& point, const NiAVObject* object);

    char m_pad[0x37c];
    float distanceToBound;  // +0x37c
};

// src: reasoned name. Stores how far the point lies outside the object's world bound (0 when inside).
void BoundDistanceTracker::UpdateDistance(const NiPoint3& point, const NiAVObject* object)
{
    if (object)
    {
        float dx = point.x - object->worldBound.center.x;
        float dy = point.y - object->worldBound.center.y;
        float dz = point.z - object->worldBound.center.z;
        float distance = sqrtf(dx * dx + dy * dy + dz * dz) - object->worldBound.radius;
        distanceToBound = distance > 0.0f ? distance : 0.0f;
    }
}
}   // namespace ns_bhkCharacterController_UpdateLODDistance
