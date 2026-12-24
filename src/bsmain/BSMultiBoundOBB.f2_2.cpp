// Functions of bsmain/BSMultiBoundOBB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141cacf10
namespace ns_BSMultiBoundOBB_CheckBound_NiBound {
struct BoundPoint
{
    float x, y, z;
    BoundPoint(const BoundPoint& p) : x(p.x), y(p.y), z(p.z) {}
};

struct BoundAxis
{
    float x, y, z, w;
    BoundAxis(const BoundAxis& a) : x(a.x), y(a.y), z(a.z), w(a.w) {}
};

struct BoundingSphere
{
    BoundPoint center;
    float radius;
};

struct BSMultiBoundOBB
{
    unsigned char shapeBase[32];
    BoundPoint center;
    float centerW;
    float halfExtent[4];
    BoundAxis axis[3];
    int CheckBound(const BoundingSphere& sphere) const;
};

int BSMultiBoundOBB::CheckBound(const BoundingSphere& sphere) const
{
    bool contained = true;
    bool overlaps = true;
    const BoundPoint& boxCenter = this->center;
    const float radius = sphere.radius;
    const BoundPoint sphereCenter = sphere.center;
    const float& extentX = this->halfExtent[0];
    {
        const BoundAxis normal = this->axis[0];
        const float projected = sphereCenter.x * normal.x + normal.y * sphereCenter.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + normal.y * boxCenter.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentX - radius) > 0.0f);
        overlaps &= !(distance - (extentX + radius) > 0.0f);
    }
    const float& extentY = this->halfExtent[1];
    if (contained || overlaps) {
        const BoundAxis normal = this->axis[1];
        const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
        const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
        const float distance = fabsf(projected - plane);
        if (contained)
            contained &= !(distance - (extentY - radius) > 0.0f);
        overlaps &= !(distance - (extentY + radius) > 0.0f);

        const float& extentZ = this->halfExtent[2];
        if (contained || overlaps) {
            const BoundAxis normal = this->axis[2];
            const float projected = sphereCenter.x * normal.x + sphereCenter.y * normal.y + sphereCenter.z * normal.z;
            const float plane = boxCenter.x * normal.x + boxCenter.y * normal.y + boxCenter.z * normal.z;
            const float distance = fabsf(projected - plane);
            if (contained)
                contained &= !(distance - (extentZ - radius) > 0.0f);
            overlaps &= !(distance - (extentZ + radius) > 0.0f);
            if (contained)
                return 2;
        }
    }
    return overlaps ? 1 : 0;
}
}   // namespace ns_BSMultiBoundOBB_CheckBound_NiBound
