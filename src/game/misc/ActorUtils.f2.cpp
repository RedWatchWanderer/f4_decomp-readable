// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140ca67a0
namespace ns_ActorUtils_ApplyActorRotation {
// src: PC_PDB_2019 0x140ca67a0

class NiMatrix3 {
public:
    float m[3][4];
};

class Actor {
public:
    static NiMatrix3& GetActorOrientation(NiPoint3 const& arRotation, NiMatrix3& arMatrix);
};

class BSUtilities {
public:
    static void RotateVector(NiPoint3& arVector, float afAngle, unsigned int uiAxis);
};

namespace ActorUtils {

void ApplyActorRotation(NiPoint3 const& arActorRotation, NiPoint3& arVector)
{
    if (arActorRotation.x == 0.0f && arActorRotation.y == 0.0f)
    {
        return BSUtilities::RotateVector(arVector, -arActorRotation.z, 2u);
    }
    else
    {
        NiMatrix3 actorOrientation;
        NiMatrix3& mat = Actor::GetActorOrientation(arActorRotation, actorOrientation);
        // Declaration order y,x,z reproduces the original's xmm register assignment.
        float y = arVector.y, x = arVector.x, z = arVector.z;
        float xr = x * mat.m[0][0] + y * mat.m[1][0] + z * mat.m[2][0];
        float yr = x * mat.m[0][1] + y * mat.m[1][1] + z * mat.m[2][1];
        float zr = x * mat.m[0][2] + y * mat.m[1][2] + z * mat.m[2][2];
        arVector.z = zr; arVector.x = xr; arVector.y = yr;
    }
}

} // namespace ActorUtils
}   // namespace ns_ActorUtils_ApplyActorRotation

// @f4 0x140ca6870
namespace ns_ActorUtils_ApplyActorRotationInverse {
// src: FNV inverse matrix vector-transform reference; target zero-X/Y shortcut, matrix conversion/inversion helpers, padded rows and failure-zero behavior recovered from FO4.
struct Point;struct Row{float x,y,z,w;};struct Matrix{union{Row rows[3];__m128 simd[3];};bool NiMatrix3_Inverse_NiMatrix3(Matrix*);};struct Point{float x,y,z;Point(){}Point(float a,float b,float c):x(a),y(b),z(c){}Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}Point operator*(const Matrix& m)const{return Point(x*m.rows[0].x+y*m.rows[1].x+z*m.rows[2].x,x*m.rows[0].y+y*m.rows[1].y+z*m.rows[2].y,x*m.rows[0].z+y*m.rows[1].z+z*m.rows[2].z);}Matrix* Actor_GetActorOrientation_NiPoint3_NiMatrix3(Matrix*);void BSUtilities_RotateVector_NiPoint3_float_u_int(float,unsigned);};
void ActorUtils_ApplyActorRotationInverse(Point* axis,Point* vector){if(axis->x==0.f&&axis->y==0.f){vector->BSUtilities_RotateVector_NiPoint3_float_u_int(axis->z,2);return;}else{Matrix matrix,inverse;if(!axis->Actor_GetActorOrientation_NiPoint3_NiMatrix3(&matrix)->NiMatrix3_Inverse_NiMatrix3(&inverse)){inverse.simd[0]=_mm_setzero_ps();inverse.simd[1]=_mm_setzero_ps();inverse.simd[2]=_mm_setzero_ps();}*vector=*vector*inverse;}}
}   // namespace ns_ActorUtils_ApplyActorRotationInverse

// @f4 0x140ca6970
namespace ns_ActorUtils_GetActorAimHeading {
extern "C" void CombatUtilities_CalculateHeadingVector_float_float_NiPoint3_NiPoint3(float a, float b, void* out, void* self);
extern "C" float NiPoint3_GetZAngleFromVector(void* self);
extern "C" float NiPoint2_ZERO;
extern "C" float NiPoint2_ZERO_y;

struct Cls {
    float x;
    float y;
    float z;
};

extern "C" float ActorUtils_GetActorAimHeading(Cls* self, Cls* other)
{
    if (self->x == 0.0f && self->y == 0.0f) {
        return self->z + other->x;
    }
    if (other->x == NiPoint2_ZERO && NiPoint2_ZERO_y == other->y) {
        return self->z;
    }
    float tmp[4];
    CombatUtilities_CalculateHeadingVector_float_float_NiPoint3_NiPoint3(other->x, other->y, self, tmp);
    return NiPoint3_GetZAngleFromVector(tmp);
}
}   // namespace ns_ActorUtils_GetActorAimHeading

// @f4 0x140ca69e0
namespace ns_ActorUtils_GetActorAimLooking {
struct Vec2 {
    float x;
    float y;
};

struct AngleScratch {
    float a;
    float b;
    float c;
};

extern float NiPoint2_ZERO;
extern float NiPoint2_ZERO_y;
extern float real_bf800000;
extern float real_3f800000;
extern float NI_HALF_PI_ActorUtils;
extern void CombatUtilities_CalculateHeadingVector_float_float_NiPoint3_NiPoint3(float x, float y, Vec2* v, AngleScratch* out);

float ActorUtils_GetActorAimLooking(Vec2* a, Vec2* b)
{
    if (a->x == 0.0f && a->y == 0.0f)
        return a->x + b->y;

    if (b->x == NiPoint2_ZERO && NiPoint2_ZERO_y == b->y)
        return a->x;

    AngleScratch scratch;
    CombatUtilities_CalculateHeadingVector_float_float_NiPoint3_NiPoint3(b->x, b->y, a, &scratch);
    float t = scratch.c;

    float result;
    if (t > real_bf800000) {
        if (t < real_3f800000)
            result = asinf(t);
        else
            result = NI_HALF_PI_ActorUtils;
    } else {
        result = -NI_HALF_PI_ActorUtils;
    }
    return -result;
}
}   // namespace ns_ActorUtils_GetActorAimLooking

// @f4 0x140ca6f90
namespace ns_ActorUtils_ShouldFrenziedAttack {
struct Handler
{
    virtual void vf0();
    virtual float vf1(void* p);
};

struct Aggressor
{
    char pad[0x58];
    Handler handler;
};

struct Target
{
    uint8_t pad0[0x2d0];
    uint32_t flags;
};

struct Holder
{
    uint8_t pad0[0x418];
    void* value;
};

extern Target* TESObjectREFR_pPlayerRefr;
int Actor_GetActorAggression();
void* BSTSingletonImplicit_ActorValue_QInstance();

bool ActorUtils_ShouldFrenziedAttack(Aggressor& arAggressor, Target const& arTarget, bool& arAttack)
{
    bool result = Actor_GetActorAggression() == 3;
    arAttack = result;
    if (result)
    {
        if (&arTarget == TESObjectREFR_pPlayerRefr || ((uint8_t)(arTarget.flags >> 0x1a) & 1))
        {
            void* holder = BSTSingletonImplicit_ActorValue_QInstance();
            void* vtable = *(void**)((char*)&arAggressor + 0x58);
            void* self = (char*)&arAggressor + 0x58;
            void* value = ((Holder*)holder)->value;
            float f = ((float(__fastcall*)(void*, void*))(*(void**)((char*)vtable + 8)))(self, value);
            if (f != 0.0f)
                arAttack = false;
        }
    }
    return result;
}
}   // namespace ns_ActorUtils_ShouldFrenziedAttack
