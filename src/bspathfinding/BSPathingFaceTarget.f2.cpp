// Functions of bspathfinding/BSPathingFaceTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142534a00
namespace ns_BSPathingFaceTarget_IsWithinTolerance {
extern float real_40490fdb;
extern float real_c0490fdb;
extern float real_40c90fdb;

struct Vec {
    float x, y, z, w;
};

struct Target {
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void GetRotation(Vec* out);
};

struct Limits {
    char pad00[0x14];
    float minAngle;             // 0x14
    float maxAngle;             // 0x18

    bool BSPathingFaceTarget_IsWithinTolerance(Target* target);
};

void BSPathingFaceTarget_ComputeTargetAngle_IMovementState_NiPoint3(Limits* self, Target* target, Vec* out);

bool Limits::BSPathingFaceTarget_IsWithinTolerance(Target* target) {
    Vec a;
    Vec b;
    BSPathingFaceTarget_ComputeTargetAngle_IMovementState_NiPoint3(this, target, &a);
    target->GetRotation(&b);
    float d = a.z - b.z;
    if (d > real_40490fdb)
        d = fmodf(d - real_c0490fdb, real_40c90fdb) - real_40490fdb;
    else if (d < real_c0490fdb)
        d = fmodf(d - real_c0490fdb, real_40c90fdb) + real_40490fdb;
    if (-minAngle > d || d > maxAngle)
        return false;
    return true;
}
}   // namespace ns_BSPathingFaceTarget_IsWithinTolerance
