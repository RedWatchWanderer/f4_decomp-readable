// Functions of bspathfinding/MovementStateTweener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <intrin.h>
#include <DirectXMath.h>

// @f4 0x14254ddb0
namespace ns_MovementStateTweener_DoGetMovementSpeed {
__declspec(align(16)) struct NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) struct NiMatrix3
{
    NiPoint3A row[3];
};

struct MovementStateFollowPath
{
    void* m0;
    void* m8;

    float MovementStateTweener_DoGetMovementSpeed() const;
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiPoint3_UNIT_Y;
extern float NiPoint3_UNIT_Y_y;
extern float NiPoint3_UNIT_Y_z;
extern void* IMovementQueryTweener_TypeString;

void MovementUtils_ComputeRotationFromEulerAngles(float, float, float, NiMatrix3&);

float MovementStateFollowPath::MovementStateTweener_DoGetMovementSpeed() const
{
    void* p = m8;
    if (p != 0)
    {
        void* q = (*(void* (**)(void*, void*))(*(uint64_t*)p + 0x18))(p, &IMovementQueryTweener_TypeString);
        if (q != 0)
        {
            NiPoint3A angles;
            void* p0 = *(void**)((uint8_t*)this - 8);
            (*(void (**)(void*, NiPoint3A*))(*(uint64_t*)p0 + 0x48))(p0, &angles);
            NiMatrix3 mat;
            MovementUtils_ComputeRotationFromEulerAngles(angles.z, angles.x, angles.y, mat);
            NiPoint3 vel;
            vel.x = NiPoint3_ZERO_2;
            vel.y = NiPoint3_ZERO_y;
            vel.z = NiPoint3_ZERO_z;
            float f = 0.0f;
            (*(void (**)(void*, NiPoint3*, float*))(*(uint64_t*)q + 0x18))(q, &vel, &f);
            NiPoint3A velA;
            velA.x = vel.x;
            velA.y = vel.y;
            velA.z = vel.z;
            void* p0b = *(void**)((uint8_t*)this - 8);
            float speed = (*(float (**)(void*))(*(uint64_t*)p0b + 0x28))(p0b);
            angles.x = mat.row[0].x * NiPoint3_UNIT_Y + mat.row[1].x * NiPoint3_UNIT_Y_y + mat.row[2].x * NiPoint3_UNIT_Y_z;
            angles.y = mat.row[0].y * NiPoint3_UNIT_Y + mat.row[1].y * NiPoint3_UNIT_Y_y + mat.row[2].y * NiPoint3_UNIT_Y_z;
            angles.z = mat.row[0].z * NiPoint3_UNIT_Y + mat.row[1].z * NiPoint3_UNIT_Y_y + mat.row[2].z * NiPoint3_UNIT_Y_z;
            __m128 m0 = _mm_load_ps(&angles.x);
            __m128 ms = _mm_set1_ps(speed);
            __m128 mv = _mm_load_ps(&velA.x);
            __m128 diff = _mm_sub_ps(_mm_mul_ps(m0, ms), mv);
            NiPoint3A d;
            _mm_store_ps(&d.x, diff);
            return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
        }
    }
    void* p0 = *(void**)((uint8_t*)this - 8);
    return (*(float (**)(void*))(*(uint64_t*)p0 + 0x28))(p0);
}
}   // namespace ns_MovementStateTweener_DoGetMovementSpeed
