// Functions of shared/tesforms/world/BGSWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x140390df0
namespace ns_BGSWorldLocation_GetDistance {
// The distance returned for mismatched parents.  src: reasoned name
extern "C" float real_7f7fffff;

// The positioned point.  src: reasoned name
struct PositionedPoint {
    float m_fX;            // +0x00
    float m_fY;            // +0x04
    float m_fZ;            // +0x08
    uint8_t m_pad00c[4];
    void* m_pField10;      // +0x10
};

// Returns the distance between two points that share a parent.  src: reasoned name
float BGSWorldLocation_GetDistance(PositionedPoint* a, PositionedPoint* b)
{
    if (a->m_pField10 != b->m_pField10)
        return real_7f7fffff;

    float dx = b->m_fX - a->m_fX;
    float dy = b->m_fY - a->m_fY;
    float dz = b->m_fZ - a->m_fZ;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}
}   // namespace ns_BGSWorldLocation_GetDistance

// @f4 0x140390ea0
namespace ns_BGSWorldLocation_GetModifiedDistance {
class TESForm;
struct BGSWorldLocation // src: PDB 1.10.155
{
    NiPoint3 Point;
    TESForm* pSpace;
};

extern const float real_7f7fffff;

// BGSWorldLocation::GetModifiedDistance  // src: PDB 1.10.155
float BGSWorldLocation_GetModifiedDistance(BGSWorldLocation* thisLocation,
                    const BGSWorldLocation* arWorldLocation,
                    const NiPoint3* arCoordMult)
{
    if (thisLocation->pSpace != arWorldLocation->pSpace)
        return real_7f7fffff;

    float dx = (arWorldLocation->Point.x - thisLocation->Point.x) * arCoordMult->x;
    float dy = (arWorldLocation->Point.y - thisLocation->Point.y) * arCoordMult->y;
    float dz = (arWorldLocation->Point.z - thisLocation->Point.z) * arCoordMult->z;

    float dy2 = dy * dy;
    float dz2 = dz * dz;
    float dx2 = dx * dx;

    return sqrtf(dy2 + dx2 + dz2);
}
}   // namespace ns_BGSWorldLocation_GetModifiedDistance
